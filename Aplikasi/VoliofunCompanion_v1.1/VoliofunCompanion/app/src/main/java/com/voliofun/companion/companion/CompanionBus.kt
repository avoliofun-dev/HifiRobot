package com.voliofun.companion.companion

import android.content.ComponentName
import android.content.Context
import android.provider.Settings
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.flow.update
import java.text.SimpleDateFormat
import java.util.Date
import java.util.Locale

enum class NavigationDirection(val wireValue: String) {
    LEFT("LEFT"),
    RIGHT("RIGHT"),
    STRAIGHT("STRAIGHT"),
    UTURN("UTURN"),
    ARRIVED("ARRIVED"),
    UNKNOWN("UNKNOWN")
}

enum class NavigationAvailability {
    INACTIVE,
    ACTIVE,
    UNAVAILABLE
}

data class NavigationUiState(
    val availability: NavigationAvailability = NavigationAvailability.INACTIVE,
    val direction: NavigationDirection = NavigationDirection.UNKNOWN,
    val distance: String = "",
    val sourceApp: String = "",
    val statusMessage: String = "Belum ada navigasi aktif"
)

data class ForwardedNotificationItem(
    val id: String,
    val timestamp: String,
    val packageName: String,
    val appName: String,
    val sender: String,
    val message: String,
    val kind: String // "notification", "call", "navigation"
)

data class CompanionUiState(
    val notificationAccessEnabled: Boolean = false,
    val masterForwardingEnabled: Boolean = true,
    val navigationForwardingEnabled: Boolean = true,
    val callForwardingEnabled: Boolean = true,
    val hideMessagePreview: Boolean = false,
    val filterSensitiveNotifications: Boolean = true,
    val maxTextLength: Int = 240,
    val batteryIntervalSec: Int = 60,
    val batteryLevel: Int = -1,
    val batteryCharging: Boolean = false,
    val wifiConnected: Boolean = false,
    val forwardedCount: Int = 0,
    val allowedPackages: Set<String> = CompanionBus.DEFAULT_ALLOWED_PACKAGES,
    val recentNotifications: List<ForwardedNotificationItem> = emptyList(),
    val navigationState: NavigationUiState = NavigationUiState()
)

object CompanionBus {
    private const val PREFS_NAME = "voliofun_smart_display_prefs"
    private const val KEY_MASTER_FORWARD = "master_forwarding"
    private const val KEY_NAV_FORWARD = "nav_forwarding"
    private const val KEY_CALL_FORWARD = "call_forwarding"
    private const val KEY_HIDE_PREVIEW = "hide_preview"
    private const val KEY_FILTER_SENSITIVE = "filter_sensitive"
    private const val KEY_MAX_LENGTH = "max_text_length"
    private const val KEY_BATTERY_INTERVAL = "battery_interval_sec"
    private const val KEY_ALLOWED_PACKAGES = "allowed_packages"

    val DEFAULT_ALLOWED_PACKAGES = setOf(
        "com.whatsapp",
        "com.whatsapp.w4b",
        "com.google.android.gm",
        "com.instagram.android",
        "org.telegram.messenger",
        "com.facebook.katana",
        "com.facebook.orca",
        "com.google.android.youtube",
        "com.zhiliaoapp.musically",
        "com.ss.android.ugc.trill",
        "com.google.android.apps.messaging",
        "com.android.mms",
        "com.google.android.apps.maps",
        "com.waze"
    )

    private val _state = MutableStateFlow(CompanionUiState())
    val state: StateFlow<CompanionUiState> = _state.asStateFlow()

    private val timeFormat = SimpleDateFormat("HH:mm:ss", Locale.getDefault())

    @Volatile
    private var initialized = false

    @Volatile
    private var appContext: Context? = null

    @Volatile
    private var transmitter: ((String) -> Boolean)? = null

    @Volatile
    private var disconnectHandler: (() -> Unit)? = null

    fun registerDisconnectHandler(handler: (() -> Unit)?) {
        disconnectHandler = handler
    }

    fun requestDisconnect() {
        disconnectHandler?.invoke()
    }

    fun init(context: Context) {
        if (initialized) return
        synchronized(this) {
            if (initialized) return
            val appCtx = context.applicationContext
            appContext = appCtx
            val prefs = appCtx.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
            val savedPackages = prefs.getStringSet(KEY_ALLOWED_PACKAGES, null)
            _state.update {
                it.copy(
                    masterForwardingEnabled = prefs.getBoolean(KEY_MASTER_FORWARD, true),
                    navigationForwardingEnabled = prefs.getBoolean(KEY_NAV_FORWARD, true),
                    callForwardingEnabled = prefs.getBoolean(KEY_CALL_FORWARD, true),
                    hideMessagePreview = prefs.getBoolean(KEY_HIDE_PREVIEW, false),
                    filterSensitiveNotifications = prefs.getBoolean(KEY_FILTER_SENSITIVE, true),
                    maxTextLength = prefs.getInt(KEY_MAX_LENGTH, 240).coerceIn(40, 240),
                    batteryIntervalSec = prefs.getInt(KEY_BATTERY_INTERVAL, 60).coerceIn(15, 300),
                    allowedPackages = savedPackages?.toSet() ?: DEFAULT_ALLOWED_PACKAGES
                )
            }
            initialized = true
        }
        refreshNotificationAccess(context)
    }

    fun registerTransmitter(handler: ((String) -> Boolean)?) {
        transmitter = handler
    }

    fun sendJsonIfConnected(jsonLine: String): Boolean {
        return transmitter?.invoke(jsonLine) == true
    }

    fun refreshNotificationAccess(context: Context) {
        val enabledListeners = Settings.Secure.getString(
            context.contentResolver,
            "enabled_notification_listeners"
        ) ?: ""
        val componentName = ComponentName(
            context.packageName,
            "com.voliofun.companion.notification.VoliofunNotificationListener"
        )
        val isEnabled = enabledListeners.contains(componentName.flattenToString()) ||
            enabledListeners.contains(componentName.flattenToShortString())
        _state.update { it.copy(notificationAccessEnabled = isEnabled) }
    }

    fun setMasterForwarding(enabled: Boolean) {
        _state.update { it.copy(masterForwardingEnabled = enabled) }
        savePref { putBoolean(KEY_MASTER_FORWARD, enabled) }
    }

    fun setNavigationForwarding(enabled: Boolean) {
        _state.update { it.copy(navigationForwardingEnabled = enabled) }
        savePref { putBoolean(KEY_NAV_FORWARD, enabled) }
    }

    fun setCallForwarding(enabled: Boolean) {
        _state.update { it.copy(callForwardingEnabled = enabled) }
        savePref { putBoolean(KEY_CALL_FORWARD, enabled) }
    }

    fun setHideMessagePreview(hide: Boolean) {
        _state.update { it.copy(hideMessagePreview = hide) }
        savePref { putBoolean(KEY_HIDE_PREVIEW, hide) }
    }

    fun setFilterSensitive(filter: Boolean) {
        _state.update { it.copy(filterSensitiveNotifications = filter) }
        savePref { putBoolean(KEY_FILTER_SENSITIVE, filter) }
    }

    fun setMaxTextLength(length: Int) {
        val clamped = length.coerceIn(40, 240)
        _state.update { it.copy(maxTextLength = clamped) }
        savePref { putInt(KEY_MAX_LENGTH, clamped) }
    }

    fun setBatteryIntervalSec(seconds: Int) {
        val clamped = seconds.coerceIn(15, 300)
        _state.update { it.copy(batteryIntervalSec = clamped) }
        savePref { putInt(KEY_BATTERY_INTERVAL, clamped) }
    }

    fun togglePackageAllowed(packageName: String, enabled: Boolean) {
        _state.update { current ->
            val updated = if (enabled) {
                current.allowedPackages + packageName
            } else {
                current.allowedPackages - packageName
            }
            savePref { putStringSet(KEY_ALLOWED_PACKAGES, updated) }
            current.copy(allowedPackages = updated)
        }
    }

    fun updateBattery(level: Int, charging: Boolean) {
        _state.update { it.copy(batteryLevel = level, batteryCharging = charging) }
    }

    fun updateWifi(connected: Boolean) {
        _state.update { it.copy(wifiConnected = connected) }
    }

    fun updateNavigation(navState: NavigationUiState) {
        _state.update { it.copy(navigationState = navState) }
    }

    fun recordForwarded(
        id: String,
        packageName: String,
        appName: String,
        sender: String,
        message: String,
        kind: String
    ) {
        val item = ForwardedNotificationItem(
            id = id,
            timestamp = timeFormat.format(Date()),
            packageName = packageName,
            appName = appName,
            sender = sender,
            message = message,
            kind = kind
        )
        _state.update { current ->
            current.copy(
                forwardedCount = current.forwardedCount + 1,
                recentNotifications = (listOf(item) + current.recentNotifications).take(40)
            )
        }
    }

    fun clearHistory() {
        _state.update { it.copy(recentNotifications = emptyList(), forwardedCount = 0) }
    }

    private inline fun savePref(block: android.content.SharedPreferences.Editor.() -> Unit) {
        val ctx = appContext ?: return
        ctx.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE).edit().apply(block).apply()
    }
}
