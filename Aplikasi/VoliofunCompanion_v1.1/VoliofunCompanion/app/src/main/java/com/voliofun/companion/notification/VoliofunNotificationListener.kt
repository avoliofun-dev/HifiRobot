package com.voliofun.companion.notification

import android.service.notification.NotificationListenerService
import android.service.notification.StatusBarNotification
import com.voliofun.companion.companion.CompanionBus

class VoliofunNotificationListener : NotificationListenerService() {
    private lateinit var processor: NotificationProcessor

    override fun onCreate() {
        super.onCreate()
        CompanionBus.init(applicationContext)
        processor = NotificationProcessor(applicationContext)
    }

    override fun onListenerConnected() {
        super.onListenerConnected()
        CompanionBus.refreshNotificationAccess(applicationContext)
    }

    override fun onListenerDisconnected() {
        super.onListenerDisconnected()
        CompanionBus.refreshNotificationAccess(applicationContext)
    }

    override fun onNotificationPosted(sbn: StatusBarNotification?) {
        if (sbn == null) return
        processor.processPosted(sbn)
    }

    override fun onNotificationRemoved(sbn: StatusBarNotification?) {
        if (sbn == null) return
        processor.processRemoved(sbn)
    }
}
