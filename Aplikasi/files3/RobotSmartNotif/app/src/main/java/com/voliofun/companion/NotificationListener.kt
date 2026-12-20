package com.voliofun.companion

import android.app.Notification
import android.os.Bundle
import android.service.notification.NotificationListenerService
import android.service.notification.StatusBarNotification

/**
 * Membaca notifikasi WhatsApp lewat API resmi NotificationListenerService.
 * Isi pesan tidak disimpan: hanya satu angka hash untuk membuang duplikat.
 */
class NotificationListener : NotificationListenerService() {
    private val chatApps = setOf("com.whatsapp", "com.whatsapp.w4b")
    private var lastHash = 0
    private var lastTime = 0L
    private var callKey: String? = null

    override fun onNotificationPosted(sbn: StatusBarNotification) {
        if (!LinkHub.forwardEnabled(this) || !LinkHub.connected) return
        val n = sbn.notification
        val extras = n.extras

        // Panggilan masuk (belum diangkat; notifikasi panggilan berlangsung punya stopwatch)
        if (n.category == Notification.CATEGORY_CALL && !extras.getBoolean(Notification.EXTRA_SHOW_CHRONOMETER)) {
            val caller = extras.getCharSequence(Notification.EXTRA_TITLE)?.toString().orEmpty()
            callKey = sbn.key
            LinkHub.send(MessageProtocol.call(caller.ifBlank { "Tidak dikenal" }))
            return
        }

        if (sbn.packageName !in chatApps) return
        if (n.flags and Notification.FLAG_GROUP_SUMMARY != 0 || sbn.isOngoing) return

        val title = extras.getCharSequence(Notification.EXTRA_TITLE)?.toString().orEmpty().trim()
        if (title.isEmpty()) return

        @Suppress("DEPRECATION")
        val last = extras.getParcelableArray(Notification.EXTRA_MESSAGES)?.lastOrNull() as? Bundle
        var text = (last?.getCharSequence("text") ?: extras.getCharSequence(Notification.EXTRA_TEXT))
            ?.toString().orEmpty().trim()
        if (text.isEmpty()) return
        val person = last?.getCharSequence("sender")?.toString().orEmpty()
        if (extras.getBoolean(Notification.EXTRA_IS_GROUP_CONVERSATION) && person.isNotEmpty()) {
            text = "$person: $text"
        }

        // Buang duplikat (WhatsApp sering memperbarui notifikasi yang sama)
        val hash = (title + "\u0000" + text).hashCode()
        val now = System.currentTimeMillis()
        if (hash == lastHash && now - lastTime < 4000) return
        lastHash = hash
        lastTime = now

        val shown = if (LinkHub.hideContent(this)) "Pesan baru" else text
        LinkHub.send(MessageProtocol.notification(title, shown))
    }

    override fun onNotificationRemoved(sbn: StatusBarNotification) {
        if (sbn.key == callKey) {
            callKey = null
            LinkHub.send(MessageProtocol.callEnd())
        }
    }
}
