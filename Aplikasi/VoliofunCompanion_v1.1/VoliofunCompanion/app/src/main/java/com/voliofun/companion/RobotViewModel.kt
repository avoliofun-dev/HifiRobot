package com.voliofun.companion

import android.annotation.SuppressLint
import android.app.Application
import android.bluetooth.BluetoothAdapter
import android.bluetooth.BluetoothDevice
import android.os.Handler
import android.os.Looper
import androidx.lifecycle.AndroidViewModel
import com.voliofun.companion.battery.BatteryMonitor
import com.voliofun.companion.companion.CompanionBus
import com.voliofun.companion.service.BluetoothForegroundService
import com.voliofun.companion.companion.CompanionUiState
import kotlinx.coroutines.flow.MutableSharedFlow
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asSharedFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.flow.update
import java.text.SimpleDateFormat
import java.util.Date
import java.util.Locale

@SuppressLint("MissingPermission")
class RobotViewModel(application: Application) : AndroidViewModel(application) {
    private val prefs = RobotPreferences(application)
    private val mainHandler = Handler(Looper.getMainLooper())
    private val timeFormat = SimpleDateFormat("HH:mm:ss", Locale.getDefault())

    private val _uiState = MutableStateFlow(
        RobotUiState(
            savedRobotMac = prefs.lastRobotMac,
            savedRobotName = prefs.lastRobotName,
            autoReconnect = prefs.autoReconnect
        )
    )
    val uiState: StateFlow<RobotUiState> = _uiState.asStateFlow()
    val companionState: StateFlow<CompanionUiState> = CompanionBus.state
    private val batteryMonitor = BatteryMonitor(application)

    private val _snackbarEvents = MutableSharedFlow<String>(extraBufferCapacity = 8)
    val snackbarEvents = _snackbarEvents.asSharedFlow()

    private var lastCommandSent: String = ""
    private var manualDisconnectRequested = false
    private var waitingForSavedMacScan = false
    private var lastServoSentAtMs = 0L
    private var pendingServoPos: Int? = null
    private var joystickActive = false
    private var joystickX = 0
    private var joystickY = 0
    private val joystickLoopRunnable = object : Runnable {
        override fun run() {
            if (!joystickActive) return
            if (_uiState.value.connectionState == ConnectionState.CONNECTED) {
                sendRaw(MessageProtocol.command("drive $joystickX $joystickY"))
            }
            mainHandler.postDelayed(this, 100L)
        }
    }
    private val pendingServoRunnable = Runnable {
        val pos = pendingServoPos ?: return@Runnable
        pendingServoPos = null
        lastServoSentAtMs = System.currentTimeMillis()
        sendRaw(MessageProtocol.command("servo $pos"))
    }

    private val bluetoothAdapter: BluetoothAdapter?
        get() = getApplication<Application>()
            .getSystemService(android.bluetooth.BluetoothManager::class.java)
            ?.adapter

    private val btManager = BluetoothManager(
        onStatus = { state, text, name, mac ->
            val prevConnected = _uiState.value.connectionState == ConnectionState.CONNECTED
            val currentMode = _uiState.value.robotMode
            val triggeredManualWarning = prevConnected &&
                state == ConnectionState.DISCONNECTED &&
                !manualDisconnectRequested &&
                currentMode == RobotMode.MANUAL

            if (state == ConnectionState.CONNECTED) {
                manualDisconnectRequested = false
                if (mac != null) {
                    prefs.lastRobotMac = mac
                    prefs.lastRobotName = name
                }
                BluetoothForegroundService.start(getApplication(), name ?: "VOLIOFUN_DISPLAY")
                mainHandler.postDelayed({
                    if (_uiState.value.connectionState == ConnectionState.CONNECTED) {
                        batteryMonitor.forceSendNow()
                        sendRaw(MessageProtocol.time())
                    }
                }, 400L)
            } else if (state == ConnectionState.DISCONNECTED) {
                BluetoothForegroundService.stop(getApplication())
            }

            _uiState.update {
                it.copy(
                    connectionState = state,
                    statusText = text,
                    connectedRobotName = if (state == ConnectionState.CONNECTED) name else null,
                    connectedRobotMac = if (state == ConnectionState.CONNECTED) mac else null,
                    savedRobotMac = prefs.lastRobotMac,
                    savedRobotName = prefs.lastRobotName,
                    showManualDisconnectWarning = it.showManualDisconnectWarning || triggeredManualWarning
                )
            }
            appendLog(LogDirection.INFO, text)
        },
        onLineReceived = { line ->
            handleIncomingLine(line)
        }
    ).apply {
        autoReconnect = prefs.autoReconnect
    }

    init {
        CompanionBus.init(application)
        CompanionBus.registerTransmitter { jsonLine ->
            if (_uiState.value.connectionState == ConnectionState.CONNECTED) {
                sendRaw(jsonLine)
                true
            } else {
                false
            }
        }
        CompanionBus.registerDisconnectHandler {
            disconnect()
        }
        batteryMonitor.start()
    }

    private fun handleIncomingLine(line: String) {
        appendLog(LogDirection.RX, line)
        val ack = ResponseParser.parseJsonAck(line)
        if (ack != null) {
            val (ok, err) = ack
            if (!ok) {
                if (lastCommandSent == "motoron") {
                    _uiState.update { it.copy(motorEnabled = false) }
                }
                if (!err.isNullOrBlank()) {
                    _snackbarEvents.tryEmit("Robot error: $err")
                }
            }
            return
        }

        _uiState.update { state ->
            val updatedLines = (state.latestResponseLines + line).takeLast(40)
            var newMin = state.servoMin
            var newMax = state.servoMax
            var newPos = state.servoPosition
            var newGps = state.gpsLocations
            var newKarakter = state.activeKarakter

            if (lastCommandSent == "status" || line.contains("batas", ignoreCase = true)) {
                ResponseParser.parseServoBounds(updatedLines)?.let { (min, max) ->
                    newMin = min
                    newMax = max
                    newPos = newPos.coerceIn(min, max)
                }
            }
            if (lastCommandSent == "gpslist") {
                newGps = ResponseParser.parseGpsList(updatedLines)
            }
            if (lastCommandSent.startsWith("karakter")) {
                val lower = line.lowercase()
                listOf("ceria", "penasaran", "semangat", "kalem", "auto").firstOrNull {
                    lower.contains(it)
                }?.let { found ->
                    newKarakter = found
                }
            }

            state.copy(
                latestResponseLines = updatedLines,
                servoMin = newMin,
                servoMax = newMax,
                servoPosition = newPos,
                gpsLocations = newGps,
                activeKarakter = newKarakter
            )
        }
    }

    fun startConnectionFlow(forcePicker: Boolean = false) {
        val adapter = bluetoothAdapter
        if (adapter == null) {
            _snackbarEvents.tryEmit("Perangkat tidak mendukung Bluetooth")
            return
        }
        if (!adapter.isEnabled) {
            _snackbarEvents.tryEmit("Nyalakan Bluetooth terlebih dahulu")
            return
        }

        manualDisconnectRequested = false
        val pairedVoliofun = adapter.bondedDevices
            .filter { it.name?.startsWith("VOLIOFUN-") == true }
            .map { BluetoothDeviceItem(it.name ?: "VOLIOFUN-", it.address, isPaired = true) }
            .sortedBy { it.name }

        val savedMac = prefs.lastRobotMac
        if (!forcePicker && savedMac != null) {
            val savedPaired = adapter.bondedDevices.firstOrNull {
                it.address.equals(savedMac, ignoreCase = true)
            }
            if (savedPaired != null) {
                waitingForSavedMacScan = false
                btManager.connect(savedPaired)
                return
            }
            // Cari robot dengan MAC tersimpan via discovery
            waitingForSavedMacScan = true
            _uiState.update {
                it.copy(
                    connectionState = ConnectionState.SCANNING,
                    statusText = "Mencari robot terakhir ($savedMac)...",
                    discoveredDevices = pairedVoliofun
                )
            }
            adapter.cancelDiscovery()
            if (!adapter.startDiscovery()) {
                waitingForSavedMacScan = false
                _uiState.update {
                    it.copy(
                        connectionState = ConnectionState.DISCONNECTED,
                        statusText = "Terputus",
                        showDevicePicker = true
                    )
                }
                _snackbarEvents.tryEmit("Gagal memindai Bluetooth. Pilih dari daftar atau pasangkan dulu.")
            }
            return
        }

        // Jika belum ada MAC tersimpan dan hanya ada 1 perangkat paired, tetap scan atau langsung sambung jika tidak forcePicker
        if (!forcePicker && pairedVoliofun.size == 1) {
            val single = pairedVoliofun.first()
            selectRobot(single)
            return
        }

        waitingForSavedMacScan = false
        _uiState.update {
            it.copy(
                discoveredDevices = pairedVoliofun,
                showDevicePicker = true
            )
        }
        adapter.cancelDiscovery()
        adapter.startDiscovery()
    }

    fun onDeviceDiscovered(device: BluetoothDevice) {
        val name = device.name ?: return
        if (!name.startsWith("VOLIOFUN-")) return

        val item = BluetoothDeviceItem(
            name = name,
            address = device.address,
            isPaired = device.bondState == BluetoothDevice.BOND_BONDED
        )
        _uiState.update { state ->
            val list = state.discoveredDevices.toMutableList()
            val idx = list.indexOfFirst { it.address.equals(item.address, ignoreCase = true) }
            if (idx >= 0) list[idx] = item else list.add(item)
            state.copy(discoveredDevices = list.sortedBy { it.name })
        }

        val savedMac = prefs.lastRobotMac
        if (waitingForSavedMacScan && savedMac != null &&
            device.address.equals(savedMac, ignoreCase = true)
        ) {
            waitingForSavedMacScan = false
            bluetoothAdapter?.cancelDiscovery()
            btManager.connect(device)
        }
    }

    fun onDiscoveryFinished() {
        if (waitingForSavedMacScan) {
            waitingForSavedMacScan = false
            _uiState.update {
                it.copy(
                    connectionState = ConnectionState.DISCONNECTED,
                    statusText = "Robot terakhir tidak ditemukan",
                    showDevicePicker = true
                )
            }
        }
    }

    fun selectRobot(item: BluetoothDeviceItem) {
        waitingForSavedMacScan = false
        bluetoothAdapter?.cancelDiscovery()
        prefs.lastRobotMac = item.address
        prefs.lastRobotName = item.name
        _uiState.update {
            it.copy(
                showDevicePicker = false,
                savedRobotMac = item.address,
                savedRobotName = item.name
            )
        }
        val device = bluetoothAdapter?.getRemoteDevice(item.address)
        if (device != null) {
            btManager.connect(device)
        } else {
            _snackbarEvents.tryEmit("Gagal membuka perangkat ${item.name}")
        }
    }

    fun dismissDevicePicker() {
        bluetoothAdapter?.cancelDiscovery()
        _uiState.update { it.copy(showDevicePicker = false) }
    }

    fun disconnect() {
        manualDisconnectRequested = true
        waitingForSavedMacScan = false
        bluetoothAdapter?.cancelDiscovery()
        btManager.disconnect()
        _snackbarEvents.tryEmit("Koneksi diputuskan")
    }

    fun setAutoReconnect(enabled: Boolean) {
        prefs.autoReconnect = enabled
        btManager.autoReconnect = enabled
        _uiState.update { it.copy(autoReconnect = enabled) }
        _snackbarEvents.tryEmit(
            if (enabled) "Sambung ulang otomatis aktif" else "Sambung ulang otomatis nonaktif"
        )
    }

    fun sendCommand(commandText: String, displayTitle: String? = null) {
        if (_uiState.value.connectionState != ConnectionState.CONNECTED) {
            _snackbarEvents.tryEmit("Robot belum tersambung")
            return
        }
        lastCommandSent = commandText
        _uiState.update { state ->
            val nextMode = when (commandText) {
                "mode ai" -> RobotMode.AI
                "mode manual" -> RobotMode.MANUAL
                else -> state.robotMode
            }
            val nextServoEnabled = when (commandText) {
                "servoon" -> true
                "servooff" -> false
                else -> state.servoEnabled
            }
            val nextSound = when (commandText) {
                "sound on" -> true
                "sound off" -> false
                else -> state.soundEnabled
            }
            val nextSpontan = when (commandText) {
                "spontan on" -> true
                "spontan off" -> false
                else -> state.spontanEnabled
            }
            val nextMotor = when (commandText) {
                "motoron" -> true
                "motoroff" -> false
                else -> state.motorEnabled
            }
            val nextKarakter = if (commandText.startsWith("karakter ") && commandText.length > 9) {
                commandText.removePrefix("karakter ").trim()
            } else {
                state.activeKarakter
            }
            val nextServoPos = if (commandText == "servo center") {
                ((state.servoMin + state.servoMax) / 2f)
            } else {
                state.servoPosition
            }
            state.copy(
                robotMode = nextMode,
                servoEnabled = nextServoEnabled,
                soundEnabled = nextSound,
                spontanEnabled = nextSpontan,
                motorEnabled = nextMotor,
                activeKarakter = nextKarakter,
                servoPosition = nextServoPos,
                latestResponseTitle = displayTitle ?: commandText,
                latestResponseLines = emptyList()
            )
        }
        sendRaw(MessageProtocol.command(commandText))
        _snackbarEvents.tryEmit("Dikirim: ${displayTitle ?: commandText}")
    }

    fun sendCommandPair(first: String, second: String, displayTitle: String) {
        if (_uiState.value.connectionState != ConnectionState.CONNECTED) {
            _snackbarEvents.tryEmit("Robot belum tersambung")
            return
        }
        lastCommandSent = first
        _uiState.update {
            it.copy(
                latestResponseTitle = displayTitle,
                latestResponseLines = emptyList()
            )
        }
        sendRaw(MessageProtocol.command(first))
        sendRaw(MessageProtocol.command(second))
        _snackbarEvents.tryEmit("Dikirim: $displayTitle")
    }

    fun onServoSliderChanged(newPos: Float) {
        _uiState.update { it.copy(servoPosition = newPos) }
        if (_uiState.value.connectionState != ConnectionState.CONNECTED) return

        val posInt = newPos.toInt()
        val now = System.currentTimeMillis()
        val elapsed = now - lastServoSentAtMs
        mainHandler.removeCallbacks(pendingServoRunnable)
        if (elapsed >= 100L) {
            lastServoSentAtMs = now
            sendRaw(MessageProtocol.command("servo $posInt"))
        } else {
            pendingServoPos = posInt
            mainHandler.postDelayed(pendingServoRunnable, 100L - elapsed)
        }
    }

    fun setGeofenceRadius(radius: Int) {
        _uiState.update { it.copy(geofenceRadius = radius.coerceIn(5, 1000)) }
    }

    fun updateJoystick(x: Int, y: Int) {
        joystickX = x.coerceIn(-100, 100)
        joystickY = y.coerceIn(-100, 100)
        if (!joystickActive) {
            joystickActive = true
            mainHandler.removeCallbacks(joystickLoopRunnable)
            mainHandler.post(joystickLoopRunnable)
        }
    }

    fun releaseJoystick() {
        val wasActive = joystickActive
        joystickActive = false
        joystickX = 0
        joystickY = 0
        mainHandler.removeCallbacks(joystickLoopRunnable)
        if (wasActive && _uiState.value.connectionState == ConnectionState.CONNECTED) {
            sendRaw(MessageProtocol.command("drive 0 0"))
            sendRaw(MessageProtocol.command("motorstop"))
        }
    }

    fun sendMotorStop() {
        joystickActive = false
        joystickX = 0
        joystickY = 0
        mainHandler.removeCallbacks(joystickLoopRunnable)
        if (_uiState.value.connectionState == ConnectionState.CONNECTED) {
            sendRaw(MessageProtocol.command("motorstop"))
            _snackbarEvents.tryEmit("Dikirim: Berhenti (motorstop)")
        } else {
            _snackbarEvents.tryEmit("Robot belum tersambung")
        }
    }

    fun onAppBackgrounded() {
        joystickActive = false
        joystickX = 0
        joystickY = 0
        mainHandler.removeCallbacks(joystickLoopRunnable)
        if (_uiState.value.connectionState == ConnectionState.CONNECTED) {
            sendRaw(MessageProtocol.command("motorstop"))
        }
    }

    fun sendHome() {
        if (_uiState.value.connectionState != ConnectionState.CONNECTED) {
            _snackbarEvents.tryEmit("Robot belum tersambung")
            return
        }
        sendRaw(MessageProtocol.home())
        _snackbarEvents.tryEmit("Kembali ke tampilan wajah")
    }

    fun triggerEstop() {
        if (_uiState.value.connectionState == ConnectionState.CONNECTED) {
            sendRaw(MessageProtocol.command("estop"))
        }
        _uiState.update { it.copy(showEstopDialog = true, isEstopActive = true) }
    }

    fun triggerEstart() {
        if (_uiState.value.connectionState == ConnectionState.CONNECTED) {
            sendRaw(MessageProtocol.command("estart"))
            _snackbarEvents.tryEmit("E-START dikirim (estart)")
        } else {
            _snackbarEvents.tryEmit("Robot belum tersambung")
        }
        _uiState.update { it.copy(showEstopDialog = false, isEstopActive = false) }
    }

    fun refreshNotificationAccess() {
        CompanionBus.refreshNotificationAccess(getApplication())
    }

    fun sendBatteryNow() {
        if (_uiState.value.connectionState != ConnectionState.CONNECTED) {
            _snackbarEvents.tryEmit("Robot belum tersambung")
            return
        }
        batteryMonitor.forceSendNow()
        _snackbarEvents.tryEmit("Status baterai dikirim")
    }

    fun sendTimeNow() {
        if (_uiState.value.connectionState != ConnectionState.CONNECTED) {
            _snackbarEvents.tryEmit("Robot belum tersambung")
            return
        }
        sendRaw(MessageProtocol.time())
        _snackbarEvents.tryEmit("Waktu HP disinkronkan")
    }

    fun sendTestNotification() {
        if (_uiState.value.connectionState != ConnectionState.CONNECTED) {
            _snackbarEvents.tryEmit("Robot belum tersambung")
            return
        }
        val json = MessageProtocol.notification(
            sender = "Voliofun",
            message = "Tes notifikasi Smart Display berhasil!",
            app = "WhatsApp"
        )
        sendRaw(json)
        CompanionBus.recordForwarded(
            id = "test-${System.currentTimeMillis()}",
            packageName = "com.whatsapp",
            appName = "WhatsApp",
            sender = "Voliofun",
            message = "Tes notifikasi Smart Display berhasil!",
            kind = "notification"
        )
        _snackbarEvents.tryEmit("Notifikasi tes dikirim")
    }

    fun sendTestNavigation() {
        if (_uiState.value.connectionState != ConnectionState.CONNECTED) {
            _snackbarEvents.tryEmit("Robot belum tersambung")
            return
        }
        sendRaw(MessageProtocol.navigation(direction = "LEFT", distance = "200 m", eta = "3 mnt"))
        _snackbarEvents.tryEmit("Navigasi tes dikirim")
    }

    fun sendTestCall() {
        if (_uiState.value.connectionState != ConnectionState.CONNECTED) {
            _snackbarEvents.tryEmit("Robot belum tersambung")
            return
        }
        sendRaw(MessageProtocol.call(caller = "Andi", number = "08123456789"))
        _snackbarEvents.tryEmit("Panggilan tes dikirim")
    }

    fun dismissEstopDialog() {
        _uiState.update { it.copy(showEstopDialog = false) }
    }

    fun dismissManualDisconnectWarning() {
        _uiState.update { it.copy(showManualDisconnectWarning = false) }
    }

    fun clearRawLogs() {
        _uiState.update { it.copy(rawLogs = emptyList()) }
    }

    private fun sendRaw(jsonLine: String) {
        appendLog(LogDirection.TX, jsonLine)
        btManager.send(jsonLine)
    }

    private fun appendLog(direction: LogDirection, text: String) {
        val entry = LogEntry(
            timestamp = timeFormat.format(Date()),
            direction = direction,
            text = text
        )
        _uiState.update { state ->
            state.copy(rawLogs = (state.rawLogs + entry).takeLast(300))
        }
    }

    override fun onCleared() {
        mainHandler.removeCallbacksAndMessages(null)
        batteryMonitor.stop()
        BluetoothForegroundService.stop(getApplication())
        CompanionBus.registerTransmitter(null)
        CompanionBus.registerDisconnectHandler(null)
        btManager.disconnect()
        super.onCleared()
    }
}
