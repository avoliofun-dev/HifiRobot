package com.voliofun.companion

import android.Manifest
import android.annotation.SuppressLint
import android.bluetooth.BluetoothAdapter
import android.bluetooth.BluetoothDevice
import android.content.BroadcastReceiver
import android.content.Context
import android.content.Intent
import android.content.IntentFilter
import android.content.pm.PackageManager
import android.content.res.Configuration
import android.os.Build
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.activity.result.contract.ActivityResultContracts
import androidx.activity.viewModels
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.fillMaxHeight
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.Build
import androidx.compose.material.icons.filled.Face
import androidx.compose.material.icons.filled.Home
import androidx.compose.material.icons.filled.LocationOn
import androidx.compose.material.icons.filled.Menu
import androidx.compose.material.icons.filled.Notifications
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.vector.ImageVector
import androidx.compose.ui.platform.LocalConfiguration
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.sp
import com.voliofun.companion.ui.components.*
import com.voliofun.companion.ui.screens.*
import com.voliofun.companion.ui.theme.*
import kotlinx.coroutines.flow.collectLatest

private enum class NavTab(val label: String, val icon: ImageVector) {
    HOME("Beranda", Icons.Default.Home),
    DISPLAY("Display", Icons.Default.Notifications),
    MOTION("Gerak", Icons.Default.Build),
    FACE("Wajah", Icons.Default.Face),
    GPS("GPS", Icons.Default.LocationOn),
    MORE("Lainnya", Icons.Default.Menu)
}

@SuppressLint("MissingPermission")
class MainActivity : ComponentActivity() {
    private val viewModel: RobotViewModel by viewModels()
    private var pendingPickerAfterPermission = false

    private val permissionLauncher = registerForActivityResult(
        ActivityResultContracts.RequestMultiplePermissions()
    ) { _ ->
        val btGranted = requiredBluetoothPermissions().all {
            checkSelfPermission(it) == PackageManager.PERMISSION_GRANTED
        }
        if (btGranted) {
            viewModel.startConnectionFlow(forcePicker = pendingPickerAfterPermission)
        }
    }

    private val btReceiver = object : BroadcastReceiver() {
        override fun onReceive(context: Context, intent: Intent) {
            when (intent.action) {
                BluetoothDevice.ACTION_FOUND -> {
                    @Suppress("DEPRECATION")
                    val device = intent.getParcelableExtra<BluetoothDevice>(BluetoothDevice.EXTRA_DEVICE)
                    if (device != null) viewModel.onDeviceDiscovered(device)
                }
                BluetoothAdapter.ACTION_DISCOVERY_FINISHED -> {
                    viewModel.onDiscoveryFinished()
                }
            }
        }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()

        val filter = IntentFilter().apply {
            addAction(BluetoothDevice.ACTION_FOUND)
            addAction(BluetoothAdapter.ACTION_DISCOVERY_FINISHED)
        }
        registerReceiver(btReceiver, filter)

        setContent {
            VoliofunTheme {
                VoliofunApp(
                    viewModel = viewModel,
                    onRequestConnect = { forcePicker ->
                        ensurePermissionsAndConnect(forcePicker)
                    }
                )
            }
        }
    }

    private fun requiredBluetoothPermissions(): Array<String> =
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
            arrayOf(Manifest.permission.BLUETOOTH_CONNECT, Manifest.permission.BLUETOOTH_SCAN)
        } else {
            arrayOf(Manifest.permission.ACCESS_FINE_LOCATION)
        }

    private fun requiredAllPermissions(): Array<String> {
        val list = requiredBluetoothPermissions().toMutableList()
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            list.add(Manifest.permission.POST_NOTIFICATIONS)
        }
        return list.toTypedArray()
    }

    private fun ensurePermissionsAndConnect(forcePicker: Boolean) {
        val missingBt = requiredBluetoothPermissions().filter {
            checkSelfPermission(it) != PackageManager.PERMISSION_GRANTED
        }
        val missingAll = requiredAllPermissions().filter {
            checkSelfPermission(it) != PackageManager.PERMISSION_GRANTED
        }
        if (missingBt.isEmpty()) {
            if (missingAll.isNotEmpty()) {
                pendingPickerAfterPermission = forcePicker
                permissionLauncher.launch(missingAll.toTypedArray())
            } else {
                viewModel.startConnectionFlow(forcePicker = forcePicker)
            }
        } else {
            pendingPickerAfterPermission = forcePicker
            permissionLauncher.launch(missingAll.toTypedArray())
        }
    }

    override fun onResume() {
        super.onResume()
        viewModel.refreshNotificationAccess()
    }

    override fun onStop() {
        viewModel.onAppBackgrounded()
        super.onStop()
    }

    override fun onDestroy() {
        runCatching { unregisterReceiver(btReceiver) }
        super.onDestroy()
    }
}

@Composable
private fun VoliofunApp(
    viewModel: RobotViewModel,
    onRequestConnect: (Boolean) -> Unit
) {
    val state by viewModel.uiState.collectAsState()
    val companionState by viewModel.companionState.collectAsState()
    var selectedTab by remember { mutableStateOf(NavTab.HOME) }
    var showRawLogScreen by remember { mutableStateOf(false) }
    val snackbarHostState = remember { SnackbarHostState() }
    val isLandscape = LocalConfiguration.current.orientation == Configuration.ORIENTATION_LANDSCAPE

    LaunchedEffect(Unit) {
        viewModel.snackbarEvents.collectLatest { message ->
            snackbarHostState.currentSnackbarData?.dismiss()
            snackbarHostState.showSnackbar(message, duration = SnackbarDuration.Short)
        }
    }

    if (showRawLogScreen) {
        RawLogScreen(
            logs = state.rawLogs,
            onClear = { viewModel.clearRawLogs() },
            onBack = { showRawLogScreen = false }
        )
        return
    }

    Scaffold(
        containerColor = BgDark,
        snackbarHost = { SnackbarHost(hostState = snackbarHostState) },
        topBar = {
            TopStatusBar(
                state = state,
                onSwitchRobot = { onRequestConnect(true) },
                onQuickConnect = { onRequestConnect(false) },
                compact = isLandscape
            )
        },
        bottomBar = {
            if (!isLandscape) {
                Column {
                    PersistentEstopBar(
                        onEstop = { viewModel.triggerEstop() },
                        onEstart = { viewModel.triggerEstart() },
                        compact = false
                    )
                    NavigationBar(containerColor = SurfaceDark) {
                        NavTab.entries.forEach { tab ->
                            NavigationBarItem(
                                selected = selectedTab == tab,
                                onClick = { selectedTab = tab },
                                icon = { Icon(tab.icon, contentDescription = tab.label) },
                                label = {
                                    Text(
                                        text = tab.label,
                                        fontSize = 10.sp,
                                        maxLines = 1,
                                        overflow = TextOverflow.Ellipsis
                                    )
                                },
                                colors = NavigationBarItemDefaults.colors(
                                    selectedIconColor = CyanAccent,
                                    selectedTextColor = CyanAccent,
                                    indicatorColor = SurfaceVariantDark,
                                    unselectedIconColor = TextSecondary,
                                    unselectedTextColor = TextSecondary
                                )
                            )
                        }
                    }
                }
            }
        }
    ) { innerPadding ->
        val contentBody: @Composable (Modifier) -> Unit = { boxModifier ->
            Box(modifier = boxModifier) {
                when (selectedTab) {
                    NavTab.HOME -> HomeScreen(
                        state = state,
                        onConnect = { onRequestConnect(false) },
                        onDisconnect = { viewModel.disconnect() },
                        onSwitchRobot = { onRequestConnect(true) },
                        onToggleAutoReconnect = { viewModel.setAutoReconnect(it) },
                        onSetMode = { cmd -> viewModel.sendCommand(cmd) },
                        onShowHomeFace = { viewModel.sendHome() },
                        onOpenRawLogs = { showRawLogScreen = true }
                    )
                    NavTab.DISPLAY -> SmartDisplayScreen(
                        robotState = state,
                        companionState = companionState,
                        onRefreshAccess = { viewModel.refreshNotificationAccess() },
                        onSendBatteryNow = { viewModel.sendBatteryNow() },
                        onSendTimeNow = { viewModel.sendTimeNow() },
                        onSendTestNotification = { viewModel.sendTestNotification() },
                        onSendTestNavigation = { viewModel.sendTestNavigation() },
                        onSendTestCall = { viewModel.sendTestCall() }
                    )
                    NavTab.MOTION -> MotionScreen(
                        state = state,
                        onSendCommand = { cmd, title -> viewModel.sendCommand(cmd, title) },
                        onSendCommandPair = { first, second, title ->
                            viewModel.sendCommandPair(first, second, title)
                        },
                        onServoSliderChange = { pos -> viewModel.onServoSliderChanged(pos) },
                        onJoystickMove = { x, y -> viewModel.updateJoystick(x, y) },
                        onJoystickRelease = { viewModel.releaseJoystick() },
                        onMotorStop = { viewModel.sendMotorStop() }
                    )
                    NavTab.FACE -> FaceScreen(
                        state = state,
                        onSendCommand = { cmd, title -> viewModel.sendCommand(cmd, title) },
                        onShowHomeFace = { viewModel.sendHome() }
                    )
                    NavTab.GPS -> GpsScreen(
                        state = state,
                        onSendCommand = { cmd, title -> viewModel.sendCommand(cmd, title) },
                        onSendCommandPair = { first, second, title ->
                            viewModel.sendCommandPair(first, second, title)
                        },
                        onGeofenceRadiusChange = { radius -> viewModel.setGeofenceRadius(radius) }
                    )
                    NavTab.MORE -> MoreScreen(
                        state = state,
                        onSendCommand = { cmd, title -> viewModel.sendCommand(cmd, title) },
                        onSendCommandPair = { first, second, title ->
                            viewModel.sendCommandPair(first, second, title)
                        },
                        onOpenRawLogs = { showRawLogScreen = true }
                    )
                }
            }
        }

        if (isLandscape) {
            Row(
                modifier = Modifier
                    .fillMaxSize()
                    .padding(innerPadding)
            ) {
                NavigationRail(
                    containerColor = SurfaceDark,
                    modifier = Modifier
                        .fillMaxHeight()
                        .verticalScroll(rememberScrollState())
                ) {
                    NavTab.entries.forEach { tab ->
                        NavigationRailItem(
                            selected = selectedTab == tab,
                            onClick = { selectedTab = tab },
                            icon = { Icon(tab.icon, contentDescription = tab.label) },
                            label = {
                                Text(
                                    text = tab.label,
                                    fontSize = 10.sp,
                                    maxLines = 1,
                                    overflow = TextOverflow.Ellipsis
                                )
                            },
                            colors = NavigationRailItemDefaults.colors(
                                selectedIconColor = CyanAccent,
                                selectedTextColor = CyanAccent,
                                indicatorColor = SurfaceVariantDark,
                                unselectedIconColor = TextSecondary,
                                unselectedTextColor = TextSecondary
                            )
                        )
                    }
                }
                Column(
                    modifier = Modifier
                        .weight(1f)
                        .fillMaxHeight()
                ) {
                    contentBody(Modifier.weight(1f).fillMaxSize())
                    PersistentEstopBar(
                        onEstop = { viewModel.triggerEstop() },
                        onEstart = { viewModel.triggerEstart() },
                        compact = true
                    )
                }
            }
        } else {
            contentBody(
                Modifier
                    .fillMaxSize()
                    .padding(innerPadding)
            )
        }
    }

    if (state.showDevicePicker) {
        RobotPickerDialog(
            devices = state.discoveredDevices,
            savedMac = state.savedRobotMac,
            onSelect = { viewModel.selectRobot(it) },
            onRescan = { onRequestConnect(true) },
            onDismiss = { viewModel.dismissDevicePicker() }
        )
    }

    if (state.showEstopDialog) {
        EstopDialog(
            onDismiss = { viewModel.dismissEstopDialog() },
            onEstart = { viewModel.triggerEstart() }
        )
    }

    if (state.showManualDisconnectWarning) {
        ManualDisconnectWarningDialog(onDismiss = { viewModel.dismissManualDisconnectWarning() })
    }
}
