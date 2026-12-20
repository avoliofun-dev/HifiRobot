package com.voliofun.companion

import android.annotation.SuppressLint
import android.bluetooth.BluetoothDevice
import android.bluetooth.BluetoothSocket
import android.os.Handler
import android.os.Looper
import java.util.UUID
import java.util.concurrent.Executors
import kotlin.concurrent.thread

@SuppressLint("MissingPermission")
class BluetoothManager(
    private val onStatus: (ConnectionState, String, String?, String?) -> Unit,
    private val onLineReceived: (String) -> Unit
) {
    private val spp = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB")
    private val main = Handler(Looper.getMainLooper())
    private val writer = Executors.newSingleThreadExecutor()

    @Volatile
    private var socket: BluetoothSocket? = null

    @Volatile
    private var session = 0

    @Volatile
    private var targetDevice: BluetoothDevice? = null

    var autoReconnect: Boolean = true

    fun connect(target: BluetoothDevice) {
        session++
        main.removeCallbacksAndMessages(null)
        runCatching { socket?.close() }
        socket = null
        targetDevice = target
        open(target, session)
    }

    private fun open(target: BluetoothDevice, id: Int) {
        val devName = target.name ?: "VOLIOFUN"
        val devMac = target.address
        report(id, ConnectionState.CONNECTING, "Menyambungkan ke $devName...", devName, devMac)
        thread {
            var s: BluetoothSocket? = null
            try {
                s = target.createRfcommSocketToServiceRecord(spp)
                socket = s
                s.connect()
                report(id, ConnectionState.CONNECTED, "Tersambung ke $devName", devName, devMac)
                val input = s.inputStream.bufferedReader()
                while (true) {
                    val line = input.readLine() ?: break
                    main.post {
                        if (id == session) onLineReceived(line)
                    }
                }
            } catch (_: Exception) {
                // Ditangani di bawah saat socket ditutup
            }
            runCatching { s?.close() }
            main.post {
                if (id != session) return@post
                socket = null
                onStatus(ConnectionState.DISCONNECTED, "Terputus", devName, devMac)
                if (autoReconnect) {
                    main.postDelayed({
                        if (id == session && autoReconnect) {
                            open(target, id)
                        }
                    }, 5000)
                }
            }
        }
    }

    private fun report(
        id: Int,
        state: ConnectionState,
        text: String,
        name: String?,
        mac: String?
    ) {
        main.post {
            if (id == session) onStatus(state, text, name, mac)
        }
    }

    fun send(line: String) {
        writer.execute {
            val s = socket ?: return@execute
            try {
                s.outputStream.write((line + "\n").toByteArray())
                s.outputStream.flush()
            } catch (_: Exception) {
                runCatching { s.close() }
            }
        }
    }

    fun disconnect() {
        session++
        main.removeCallbacksAndMessages(null)
        runCatching { socket?.close() }
        socket = null
        targetDevice = null
        onStatus(ConnectionState.DISCONNECTED, "Terputus", null, null)
    }
}
