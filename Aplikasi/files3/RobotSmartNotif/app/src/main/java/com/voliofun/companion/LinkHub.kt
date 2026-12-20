package com.voliofun.companion

import android.content.Context

/** Satu koneksi Bluetooth bersama untuk aplikasi, service, dan pembaca notifikasi. */
object LinkHub {
    var statusText = "Terputus"
    var connected = false
    var statusListener: ((String, Boolean) -> Unit)? = null

    val bt: BluetoothManager by lazy {
        BluetoothManager { text, ok ->
            statusText = text
            connected = ok
            statusListener?.invoke(text, ok)
        }
    }

    fun send(line: String) {
        if (connected) bt.send(line)
    }

    private fun prefs(c: Context) = c.getSharedPreferences("voliofun", Context.MODE_PRIVATE)
    fun forwardEnabled(c: Context) = prefs(c).getBoolean("forward", true)
    fun hideContent(c: Context) = prefs(c).getBoolean("hide", false)
    fun setForward(c: Context, v: Boolean) = prefs(c).edit().putBoolean("forward", v).apply()
    fun setHide(c: Context, v: Boolean) = prefs(c).edit().putBoolean("hide", v).apply()
}
