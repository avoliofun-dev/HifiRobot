package com.voliofun.companion.notification

import android.app.Notification
import android.service.notification.StatusBarNotification
import java.util.concurrent.ConcurrentHashMap

class NotificationFilter {
    private val recentSignatures = ConcurrentHashMap<String, Long>()
    private val duplicateWindowMs = 4000L

    private val sensitiveKeywords = listOf(
        "otp", "kode verifikasi", "verification code", "pin ", "password", "kata sandi", "cvv"
    )

    fun isGroupSummary(sbn: StatusBarNotification): Boolean {
        val flags = sbn.notification?.flags ?: 0
        return (flags and Notification.FLAG_GROUP_SUMMARY) != 0
    }

    fun isSensitive(notification: Notification, title: String, text: String, filterEnabled: Boolean): Boolean {
        if (!filterEnabled) return false
        if (notification.visibility == Notification.VISIBILITY_SECRET) return true
        val combined = "$title $text".lowercase()
        return sensitiveKeywords.any { combined.contains(it) }
    }

    fun isDuplicate(packageName: String, title: String, text: String): Boolean {
        val now = System.currentTimeMillis()
        // Prune expired entries occasionally
        if (recentSignatures.size > 100) {
            recentSignatures.entries.removeIf { now - it.value > duplicateWindowMs }
        }
        val key = "$packageName|$title|$text"
        val prev = recentSignatures[key]
        if (prev != null && now - prev < duplicateWindowMs) {
            return true
        }
        recentSignatures[key] = now
        return false
    }
}
