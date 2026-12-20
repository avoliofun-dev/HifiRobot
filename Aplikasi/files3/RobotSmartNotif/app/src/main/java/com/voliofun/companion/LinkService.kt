package com.voliofun.companion

import android.app.*
import android.content.Intent
import android.content.pm.ServiceInfo
import android.os.*

/** Menjaga koneksi ke robot di latar belakang dan mengirim jam + baterai tiap 30 detik. */
class LinkService : Service() {
    private val handler = Handler(Looper.getMainLooper())
    private val tick = object : Runnable {
        override fun run() {
            sendStatus()
            handler.postDelayed(this, 30_000)
        }
    }

    override fun onCreate() {
        super.onCreate()
        val channel = "link"
        getSystemService(NotificationManager::class.java).createNotificationChannel(
            NotificationChannel(channel, "Koneksi robot", NotificationManager.IMPORTANCE_LOW))
        val open = PendingIntent.getActivity(this, 0, Intent(this, MainActivity::class.java),
            PendingIntent.FLAG_IMMUTABLE)
        val n = Notification.Builder(this, channel)
            .setContentTitle("Voliofun Companion")
            .setContentText("Menjaga koneksi ke robot")
            .setSmallIcon(android.R.drawable.stat_sys_data_bluetooth)
            .setContentIntent(open)
            .setOngoing(true)
            .build()
        if (Build.VERSION.SDK_INT >= 29) startForeground(1, n, ServiceInfo.FOREGROUND_SERVICE_TYPE_CONNECTED_DEVICE)
        else startForeground(1, n)
        handler.post(tick)
    }

    override fun onStartCommand(intent: Intent?, flags: Int, startId: Int) = START_STICKY
    override fun onBind(intent: Intent?): IBinder? = null

    override fun onDestroy() {
        handler.removeCallbacks(tick)
        super.onDestroy()
    }

    private fun sendStatus() {
        if (!LinkHub.connected) return
        LinkHub.send(MessageProtocol.time())
        val level = getSystemService(BatteryManager::class.java)
            .getIntProperty(BatteryManager.BATTERY_PROPERTY_CAPACITY)
        if (level in 0..100) LinkHub.send(MessageProtocol.battery(level))
    }
}
