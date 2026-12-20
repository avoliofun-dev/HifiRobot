package com.voliofun.companion

import android.content.Context

class RobotPreferences(context: Context) {
    private val prefs = context.getSharedPreferences("voliofun_companion_prefs", Context.MODE_PRIVATE)

    var lastRobotMac: String?
        get() = prefs.getString(KEY_LAST_MAC, null)
        set(value) {
            prefs.edit().putString(KEY_LAST_MAC, value).apply()
        }

    var lastRobotName: String?
        get() = prefs.getString(KEY_LAST_NAME, null)
        set(value) {
            prefs.edit().putString(KEY_LAST_NAME, value).apply()
        }

    var autoReconnect: Boolean
        get() = prefs.getBoolean(KEY_AUTO_RECONNECT, true)
        set(value) {
            prefs.edit().putBoolean(KEY_AUTO_RECONNECT, value).apply()
        }

    private companion object {
        const val KEY_LAST_MAC = "last_robot_mac"
        const val KEY_LAST_NAME = "last_robot_name"
        const val KEY_AUTO_RECONNECT = "auto_reconnect"
    }
}
