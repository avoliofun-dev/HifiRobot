package com.voliofun.companion.navigation

import android.app.Notification
import android.service.notification.StatusBarNotification
import com.voliofun.companion.companion.NavigationAvailability
import com.voliofun.companion.companion.NavigationDirection
import com.voliofun.companion.companion.NavigationUiState

class NotificationNavigationProvider : NavigationProvider {
    private val navPackages = setOf(
        "com.google.android.apps.maps",
        "com.waze"
    )

    private val distanceRegex = Regex(
        """\b(\d+(?:[.,]\d+)?\s*(?:m|km|meter|ft|mi))\b""",
        RegexOption.IGNORE_CASE
    )

    override fun isNavigationPackage(packageName: String): Boolean = packageName in navPackages

    override fun extractNavigation(sbn: StatusBarNotification): NavigationUiState? {
        val pkg = sbn.packageName ?: return null
        if (!isNavigationPackage(pkg)) return null

        val extras = sbn.notification?.extras ?: return null
        val title = extras.getCharSequence(Notification.EXTRA_TITLE)?.toString()?.trim().orEmpty()
        val text = extras.getCharSequence(Notification.EXTRA_TEXT)?.toString()?.trim().orEmpty()
        val subText = extras.getCharSequence(Notification.EXTRA_SUB_TEXT)?.toString()?.trim().orEmpty()
        val combined = listOf(title, text, subText).filter { it.isNotBlank() }.joinToString(" ")

        if (combined.isBlank()) {
            return NavigationUiState(
                availability = NavigationAvailability.UNAVAILABLE,
                direction = NavigationDirection.UNKNOWN,
                distance = "",
                sourceApp = appLabel(pkg),
                statusMessage = "Data navigasi tidak diekspos oleh ${appLabel(pkg)}"
            )
        }

        val direction = parseDirection(combined)
        val distance = distanceRegex.find(combined)?.groupValues?.getOrNull(1).orEmpty()

        return if (direction == NavigationDirection.UNKNOWN) {
            NavigationUiState(
                availability = NavigationAvailability.UNAVAILABLE,
                direction = NavigationDirection.UNKNOWN,
                distance = distance,
                sourceApp = appLabel(pkg),
                statusMessage = "Navigasi aktif (${appLabel(pkg)}), tetapi arah belok tidak tersedia di notifikasi"
            )
        } else {
            NavigationUiState(
                availability = NavigationAvailability.ACTIVE,
                direction = direction,
                distance = distance,
                sourceApp = appLabel(pkg),
                statusMessage = "Navigasi aktif dari ${appLabel(pkg)}"
            )
        }
    }

    override fun onNavigationRemoved(packageName: String): NavigationUiState {
        return NavigationUiState(
            availability = NavigationAvailability.INACTIVE,
            direction = NavigationDirection.UNKNOWN,
            distance = "",
            sourceApp = "",
            statusMessage = "Belum ada navigasi aktif"
        )
    }

    private fun parseDirection(text: String): NavigationDirection {
        val lower = text.lowercase()
        return when {
            lower.contains("u-turn") || lower.contains("uturn") ||
                lower.contains("putar balik") || lower.contains("balik arah") -> NavigationDirection.UTURN
            lower.contains("arrived") || lower.contains("destination") ||
                lower.contains("tiba") || lower.contains("sampai") -> NavigationDirection.ARRIVED
            lower.contains("turn left") || lower.contains("belok kiri") ||
                lower.contains("ke kiri") || lower.contains("slight left") ||
                lower.contains("sharp left") || lower.contains("keep left") -> NavigationDirection.LEFT
            lower.contains("turn right") || lower.contains("belok kanan") ||
                lower.contains("ke kanan") || lower.contains("slight right") ||
                lower.contains("sharp right") || lower.contains("keep right") -> NavigationDirection.RIGHT
            lower.contains("straight") || lower.contains("lurus") ||
                lower.contains("continue") || lower.contains("lanjutkan") -> NavigationDirection.STRAIGHT
            else -> NavigationDirection.UNKNOWN
        }
    }

    private fun appLabel(pkg: String): String = when (pkg) {
        "com.google.android.apps.maps" -> "Google Maps"
        "com.waze" -> "Waze"
        else -> pkg
    }
}
