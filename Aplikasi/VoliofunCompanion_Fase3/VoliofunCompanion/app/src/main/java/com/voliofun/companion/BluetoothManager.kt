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
class BluetoothManager(private val onStatus: (String, Boolean) -> Unit) {
    private val spp = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB")
    private val main = Handler(Looper.getMainLooper())
    private val writer = Executors.newSingleThreadExecutor()
    @Volatile private var socket: BluetoothSocket? = null
    @Volatile private var session = 0
    private var device: BluetoothDevice? = null
    var autoReconnect = true

    fun connect(target: BluetoothDevice) {
        disconnect()
        device = target
        open(target, session)
    }

    private fun open(target: BluetoothDevice, id: Int) {
        report(id, "Menyambungkan...", false)
        thread {
            var s: BluetoothSocket? = null
            try {
                s = target.createRfcommSocketToServiceRecord(spp)
                socket = s
                s.connect()
                report(id, "Tersambung", true)
                val input = s.inputStream.bufferedReader()
                while (input.readLine() != null) { /* balasan ESP32 */ }
            } catch (e: Exception) {
                // ditangani di bawah
            }
            runCatching { s?.close() }
            main.post {
                if (id != session) return@post
                socket = null
                onStatus("Terputus", false)
                if (autoReconnect) main.postDelayed({
                    if (id == session && autoReconnect) open(target, id)
                }, 5000)
            }
        }
    }

    private fun report(id: Int, text: String, connected: Boolean) {
        main.post { if (id == session) onStatus(text, connected) }
    }

    fun send(line: String) {
        writer.execute {
            val s = socket ?: return@execute
            try {
                s.outputStream.write((line + "\n").toByteArray())
            } catch (e: Exception) {
                runCatching { s.close() }
            }
        }
    }

    fun disconnect() {
        session++
        main.removeCallbacksAndMessages(null)
        runCatching { socket?.close() }
        socket = null
        onStatus("Terputus", false)
    }
}
