package com.voliofun.companion.battery

import android.content.BroadcastReceiver
import android.content.Context
import android.content.Intent
import android.content.IntentFilter
import android.net.ConnectivityManager
import android.net.NetworkCapabilities
import android.os.BatteryManager
import android.os.Handler
import android.os.Looper
import com.voliofun.companion.MessageProtocol
import com.voliofun.companion.companion.CompanionBus
import kotlin.math.abs

class BatteryMonitor(private val context: Context) {
    private val appContext = context.applicationContext
    private val handler = Handler(Looper.getMainLooper())

    private var started = false
    private var lastSentLevel = -1
    private var lastSentCharging: Boolean? = null

    private val receiver = object : BroadcastReceiver() {
        override fun onReceive(ctx: Context?, intent: Intent?) {
            if (intent?.action == Intent.ACTION_BATTERY_CHANGED) {
                readAndMaybeSend(intent)
            }
        }
    }

    private val periodicRunnable = object : Runnable {
        override fun run() {
            if (!started) return
            val statusIntent = appContext.registerReceiver(null, IntentFilter(Intent.ACTION_BATTERY_CHANGED))
            if (statusIntent != null) {
                readAndSendNow(statusIntent)
            }
            updateWifiState()
            val intervalMs = CompanionBus.state.value.batteryIntervalSec * 1000L
            handler.postDelayed(this, intervalMs)
        }
    }

    fun start() {
        if (started) return
        started = true
        appContext.registerReceiver(receiver, IntentFilter(Intent.ACTION_BATTERY_CHANGED))
        updateWifiState()
        handler.post(periodicRunnable)
    }

    fun stop() {
        if (!started) return
        started = false
        handler.removeCallbacks(periodicRunnable)
        runCatching { appContext.unregisterReceiver(receiver) }
    }

    fun forceSendNow() {
        val statusIntent = appContext.registerReceiver(null, IntentFilter(Intent.ACTION_BATTERY_CHANGED))
        if (statusIntent != null) {
            readAndSendNow(statusIntent)
        }
        updateWifiState()
    }

    private fun readAndMaybeSend(intent: Intent) {
        val (level, charging) = extractBattery(intent)
        if (level < 0) return
        CompanionBus.updateBattery(level, charging)
        val significantChange = lastSentLevel < 0 ||
            abs(level - lastSentLevel) >= 2 ||
            lastSentCharging != charging
        if (significantChange) {
            sendBattery(level, charging)
        }
    }

    private fun readAndSendNow(intent: Intent) {
        val (level, charging) = extractBattery(intent)
        if (level < 0) return
        CompanionBus.updateBattery(level, charging)
        sendBattery(level, charging)
    }

    private fun sendBattery(level: Int, charging: Boolean) {
        if (CompanionBus.sendJsonIfConnected(MessageProtocol.battery(level, charging))) {
            lastSentLevel = level
            lastSentCharging = charging
        }
    }

    private fun extractBattery(intent: Intent): Pair<Int, Boolean> {
        val level = intent.getIntExtra(BatteryManager.EXTRA_LEVEL, -1)
        val scale = intent.getIntExtra(BatteryManager.EXTRA_SCALE, 100)
        val pct = if (level >= 0 && scale > 0) (level * 100) / scale else -1
        val status = intent.getIntExtra(BatteryManager.EXTRA_STATUS, -1)
        val charging = status == BatteryManager.BATTERY_STATUS_CHARGING ||
            status == BatteryManager.BATTERY_STATUS_FULL
        return pct to charging
    }

    private fun updateWifiState() {
        val cm = appContext.getSystemService(Context.CONNECTIVITY_SERVICE) as? ConnectivityManager
        val network = cm?.activeNetwork
        val caps = cm?.getNetworkCapabilities(network)
        val wifi = caps?.hasTransport(NetworkCapabilities.TRANSPORT_WIFI) == true
        CompanionBus.updateWifi(wifi)
    }
}
