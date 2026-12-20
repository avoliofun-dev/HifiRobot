package com.voliofun.companion.notification

import android.app.Notification
import android.content.Context
import android.os.Build
import android.os.Bundle
import android.os.Parcelable
import android.service.notification.StatusBarNotification
import com.voliofun.companion.MessageProtocol
import com.voliofun.companion.companion.CompanionBus
import com.voliofun.companion.companion.NavigationAvailability
import com.voliofun.companion.navigation.NavigationProvider
import com.voliofun.companion.navigation.NotificationNavigationProvider

class NotificationProcessor(
    private val context: Context,
    private val navigationProvider: NavigationProvider = NotificationNavigationProvider(),
    private val filter: NotificationFilter = NotificationFilter()
) {
    private val callPackages = setOf(
        "com.google.android.dialer",
        "com.android.dialer",
        "com.samsung.android.incallui",
        "com.android.incallui",
        "com.whatsapp",
        "com.whatsapp.w4b"
    )

    fun processPosted(sbn: StatusBarNotification) {
        val pkg = sbn.packageName ?: return
        if (pkg == context.packageName) return

        val state = CompanionBus.state.value
        val notification = sbn.notification ?: return

        // 1. Check Navigation first (dedicated toggle)
        if (navigationProvider.isNavigationPackage(pkg)) {
            if (!state.navigationForwardingEnabled) return
            val navState = navigationProvider.extractNavigation(sbn) ?: return
            CompanionBus.updateNavigation(navState)
            if (navState.availability == NavigationAvailability.ACTIVE) {
                val json = MessageProtocol.navigation(
                    direction = navState.direction.wireValue,
                    distance = navState.distance.ifBlank { "-" },
                    eta = ""
                )
                CompanionBus.sendJsonIfConnected(json)
                CompanionBus.recordForwarded(
                    id = sbn.key,
                    packageName = pkg,
                    appName = navState.sourceApp,
                    sender = navState.direction.wireValue,
                    message = navState.distance.ifBlank { navState.statusMessage },
                    kind = "navigation"
                )
            }
            return
        }

        // 2. Check Incoming Call
        if (notification.category == Notification.CATEGORY_CALL && (pkg in callPackages || state.callForwardingEnabled)) {
            if (!state.callForwardingEnabled || !state.masterForwardingEnabled) return
            val extras = notification.extras
            val caller = extras?.getCharSequence(Notification.EXTRA_TITLE)?.toString()?.trim()
                ?.takeIf { it.isNotBlank() } ?: "Panggilan Masuk"
            val text = extras?.getCharSequence(Notification.EXTRA_TEXT)?.toString()?.trim().orEmpty()
            if (filter.isDuplicate(pkg, caller, text)) return

            CompanionBus.sendJsonIfConnected(MessageProtocol.call(caller.take(32), ""))
            CompanionBus.recordForwarded(
                id = sbn.key,
                packageName = pkg,
                appName = resolveAppName(pkg),
                sender = caller,
                message = text.ifBlank { "Panggilan masuk" },
                kind = "call"
            )
            return
        }

        // 3. Regular Notification Forwarding
        if (!state.masterForwardingEnabled) return
        if (pkg !in state.allowedPackages) return
        if (filter.isGroupSummary(sbn)) return

        val extras = notification.extras ?: return
        val (sender, rawMessage) = extractSenderAndMessage(extras)
        if (sender.isBlank() && rawMessage.isBlank()) return

        if (filter.isSensitive(notification, sender, rawMessage, state.filterSensitiveNotifications)) {
            return
        }
        if (filter.isDuplicate(pkg, sender, rawMessage)) {
            return
        }

        val appName = resolveAppName(pkg)
        val finalSender = sender.ifBlank { appName }.take(32)
        val finalMessage = if (state.hideMessagePreview) {
            "Pesan baru diterima"
        } else {
            rawMessage.ifBlank { sender }.take(state.maxTextLength)
        }

        CompanionBus.sendJsonIfConnected(
            MessageProtocol.notification(
                sender = finalSender,
                message = finalMessage,
                app = appName
            )
        )
        CompanionBus.recordForwarded(
            id = sbn.key,
            packageName = pkg,
            appName = appName,
            sender = finalSender,
            message = finalMessage,
            kind = "notification"
        )
    }

    fun processRemoved(sbn: StatusBarNotification) {
        val pkg = sbn.packageName ?: return
        if (navigationProvider.isNavigationPackage(pkg)) {
            CompanionBus.updateNavigation(navigationProvider.onNavigationRemoved(pkg))
            CompanionBus.sendJsonIfConnected(MessageProtocol.navigationEnd())
            return
        }
        if (sbn.notification?.category == Notification.CATEGORY_CALL) {
            CompanionBus.sendJsonIfConnected(MessageProtocol.callEnd())
        }
    }

    private fun extractSenderAndMessage(extras: Bundle): Pair<String, String> {
        // Try MessagingStyle messages first for richer sender/message extraction
        val messagingMessages = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            extras.getParcelableArray(Notification.EXTRA_MESSAGES, Parcelable::class.java)
        } else {
            @Suppress("DEPRECATION")
            extras.getParcelableArray(Notification.EXTRA_MESSAGES)
        }

        if (!messagingMessages.isNullOrEmpty()) {
            val lastBundle = messagingMessages.lastOrNull() as? Bundle
            if (lastBundle != null) {
                val msgText = lastBundle.getCharSequence("text")?.toString()?.trim().orEmpty()
                val msgSender = lastBundle.getCharSequence("sender")?.toString()?.trim().orEmpty()
                if (msgText.isNotBlank() || msgSender.isNotBlank()) {
                    val fallbackTitle = extras.getCharSequence(Notification.EXTRA_TITLE)?.toString()?.trim().orEmpty()
                    return (msgSender.ifBlank { fallbackTitle }) to msgText
                }
            }
        }

        val title = extras.getCharSequence(Notification.EXTRA_TITLE)?.toString()?.trim().orEmpty()
        val bigText = extras.getCharSequence(Notification.EXTRA_BIG_TEXT)?.toString()?.trim().orEmpty()
        val text = extras.getCharSequence(Notification.EXTRA_TEXT)?.toString()?.trim().orEmpty()
        val body = bigText.ifBlank { text }
        return title to body
    }

    private fun resolveAppName(packageName: String): String {
        return when (packageName) {
            "com.whatsapp" -> "WhatsApp"
            "com.whatsapp.w4b" -> "WA Business"
            "com.google.android.gm" -> "Gmail"
            "com.instagram.android" -> "Instagram"
            "org.telegram.messenger" -> "Telegram"
            "com.facebook.katana" -> "Facebook"
            "com.facebook.orca" -> "Messenger"
            "com.google.android.youtube" -> "YouTube"
            "com.zhiliaoapp.musically", "com.ss.android.ugc.trill" -> "TikTok"
            "com.google.android.apps.messaging", "com.android.mms" -> "SMS"
            else -> runCatching {
                val pm = context.packageManager
                val appInfo = pm.getApplicationInfo(packageName, 0)
                pm.getApplicationLabel(appInfo).toString()
            }.getOrDefault(packageName)
        }
    }
}
