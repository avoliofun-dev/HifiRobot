package com.voliofun.companion.service

import android.app.Notification
import android.app.NotificationChannel
import android.app.NotificationManager
import android.app.PendingIntent
import android.app.Service
import android.content.Context
import android.content.Intent
import android.content.pm.ServiceInfo
import android.os.Build
import android.os.IBinder
import androidx.core.app.NotificationCompat
import com.voliofun.companion.MainActivity
import com.voliofun.companion.companion.CompanionBus

class BluetoothForegroundService : Service() {

    override fun onCreate() {
        super.onCreate()
        ensureChannel()
    }

    override fun onStartCommand(intent: Intent?, flags: Int, startId: Int): Int {
        when (intent?.action) {
            ACTION_DISCONNECT -> {
                CompanionBus.requestDisconnect()
                stopSelfCompat()
                return START_NOT_STICKY
            }
            ACTION_STOP -> {
                stopSelfCompat()
                return START_NOT_STICKY
            }
        }

        val deviceName = intent?.getStringExtra(EXTRA_DEVICE_NAME).orEmpty()
            .ifBlank { "VOLIOFUN_DISPLAY" }
        val notification = buildNotification(deviceName)

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
            startForeground(
                NOTIFICATION_ID,
                notification,
                ServiceInfo.FOREGROUND_SERVICE_TYPE_CONNECTED_DEVICE
            )
        } else {
            startForeground(NOTIFICATION_ID, notification)
        }
        return START_STICKY
    }

    override fun onBind(intent: Intent?): IBinder? = null

    private fun stopSelfCompat() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.N) {
            stopForeground(STOP_FOREGROUND_REMOVE)
        } else {
            @Suppress("DEPRECATION")
            stopForeground(true)
        }
        stopSelf()
    }

    private fun ensureChannel() {
        val manager = getSystemService(NotificationManager::class.java) ?: return
        if (manager.getNotificationChannel(CHANNEL_ID) != null) return
        val channel = NotificationChannel(
            CHANNEL_ID,
            "Koneksi Smart Display",
            NotificationManager.IMPORTANCE_LOW
        ).apply {
            description = "Menjaga koneksi Bluetooth Voliofun Companion di latar belakang"
            setShowBadge(false)
        }
        manager.createNotificationChannel(channel)
    }

    private fun buildNotification(deviceName: String): Notification {
        val openAppIntent = Intent(this, MainActivity::class.java).apply {
            flags = Intent.FLAG_ACTIVITY_SINGLE_TOP or Intent.FLAG_ACTIVITY_CLEAR_TOP
        }
        val openPendingIntent = PendingIntent.getActivity(
            this,
            0,
            openAppIntent,
            PendingIntent.FLAG_UPDATE_CURRENT or PendingIntent.FLAG_IMMUTABLE
        )

        val disconnectIntent = Intent(this, BluetoothForegroundService::class.java).apply {
            action = ACTION_DISCONNECT
        }
        val disconnectPendingIntent = PendingIntent.getService(
            this,
            1,
            disconnectIntent,
            PendingIntent.FLAG_UPDATE_CURRENT or PendingIntent.FLAG_IMMUTABLE
        )

        val state = CompanionBus.state.value
        val batteryInfo = if (state.batteryLevel >= 0) {
            " • Baterai ${state.batteryLevel}%"
        } else {
            ""
        }

        return NotificationCompat.Builder(this, CHANNEL_ID)
            .setSmallIcon(android.R.drawable.stat_sys_data_bluetooth)
            .setContentTitle("Voliofun Companion v1.1")
            .setContentText("Terhubung ke $deviceName$batteryInfo")
            .setOngoing(true)
            .setOnlyAlertOnce(true)
            .setContentIntent(openPendingIntent)
            .addAction(
                android.R.drawable.ic_menu_close_clear_cancel,
                "Putuskan",
                disconnectPendingIntent
            )
            .build()
    }

    companion object {
        private const val CHANNEL_ID = "voliofun_companion_service"
        private const val NOTIFICATION_ID = 1011
        private const val EXTRA_DEVICE_NAME = "extra_device_name"
        private const val ACTION_START = "com.voliofun.companion.action.START_SERVICE"
        private const val ACTION_STOP = "com.voliofun.companion.action.STOP_SERVICE"
        private const val ACTION_DISCONNECT = "com.voliofun.companion.action.DISCONNECT"

        fun start(context: Context, deviceName: String) {
            val intent = Intent(context, BluetoothForegroundService::class.java).apply {
                action = ACTION_START
                putExtra(EXTRA_DEVICE_NAME, deviceName)
            }
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                context.startForegroundService(intent)
            } else {
                context.startService(intent)
            }
        }

        fun stop(context: Context) {
            val intent = Intent(context, BluetoothForegroundService::class.java).apply {
                action = ACTION_STOP
            }
            runCatching { context.stopService(intent) }
        }
    }
}
