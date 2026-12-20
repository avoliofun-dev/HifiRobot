package com.voliofun.companion

import org.json.JSONObject

enum class ConnectionState {
    DISCONNECTED,
    SCANNING,
    CONNECTING,
    CONNECTED
}

enum class RobotMode(val label: String) {
    AI("AI"),
    MANUAL("MANUAL"),
    UNKNOWN("TIDAK DIKETAHUI")
}

enum class LogDirection {
    TX,
    RX,
    INFO
}

data class LogEntry(
    val timestamp: String,
    val direction: LogDirection,
    val text: String
)

data class BluetoothDeviceItem(
    val name: String,
    val address: String,
    val isPaired: Boolean
)

data class GpsLocationItem(
    val name: String,
    val detail: String
)

data class RobotUiState(
    val connectionState: ConnectionState = ConnectionState.DISCONNECTED,
    val statusText: String = "Terputus",
    val connectedRobotName: String? = null,
    val connectedRobotMac: String? = null,
    val savedRobotMac: String? = null,
    val savedRobotName: String? = null,
    val autoReconnect: Boolean = true,
    val robotMode: RobotMode = RobotMode.AI,
    val servoMin: Float = 1000f,
    val servoMax: Float = 2000f,
    val servoPosition: Float = 1500f,
    val servoEnabled: Boolean = false,
    val soundEnabled: Boolean = true,
    val activeKarakter: String = "auto",
    val spontanEnabled: Boolean = true,
    val motorEnabled: Boolean = false,
    val geofenceRadius: Int = 50,
    val latestResponseTitle: String = "Belum ada balasan",
    val latestResponseLines: List<String> = emptyList(),
    val gpsLocations: List<GpsLocationItem> = emptyList(),
    val discoveredDevices: List<BluetoothDeviceItem> = emptyList(),
    val showDevicePicker: Boolean = false,
    val showEstopDialog: Boolean = false,
    val isEstopActive: Boolean = false,
    val showManualDisconnectWarning: Boolean = false,
    val rawLogs: List<LogEntry> = emptyList()
)

object ResponseParser {
    private val numberRegex = Regex("""\d+""")
    private val listPrefixRegex = Regex("""^(?:\d+[.)]\s*|[-*•]\s*)""")

    fun parseJsonAck(line: String): Pair<Boolean, String?>? {
        val trimmed = line.trim()
        if (!trimmed.startsWith("{") || !trimmed.endsWith("}")) return null
        return try {
            val obj = JSONObject(trimmed)
            if (!obj.has("ok")) return null
            val ok = obj.optBoolean("ok", false)
            val error = if (obj.has("error")) obj.optString("error") else null
            ok to error
        } catch (_: Exception) {
            null
        }
    }

    fun parseServoBounds(lines: List<String>): Pair<Float, Float>? {
        for (line in lines) {
            if (!line.contains("batas", ignoreCase = true)) continue
            val nums = numberRegex.findAll(line).mapNotNull { it.value.toIntOrNull() }.toList()
            if (nums.size >= 2) {
                val min = nums[0]
                val max = nums[1]
                if (min < max && min >= 0 && max <= 5000) {
                    return min.toFloat() to max.toFloat()
                }
            }
        }
        return null
    }

    fun parseGpsList(lines: List<String>): List<GpsLocationItem> {
        val items = mutableListOf<GpsLocationItem>()
        for (raw in lines) {
            val line = raw.trim()
            if (line.isEmpty()) continue
            val lower = line.lowercase()
            if (lower.startsWith("gps") || lower.startsWith("daftar") ||
                lower.startsWith("lokasi") || lower.startsWith("total") ||
                lower.startsWith("---") || lower.startsWith("===") ||
                lower.contains("kosong") || lower.contains("tidak ada")
            ) {
                continue
            }
            val cleaned = line.replace(listPrefixRegex, "").trim()
            if (cleaned.isEmpty()) continue
            val nameCandidate = cleaned
                .split(Regex("""[\s:(\[,]+"""))
                .firstOrNull { it.isNotBlank() }
                ?.take(14)
                ?: continue
            items.add(GpsLocationItem(name = nameCandidate, detail = cleaned))
        }
        return items
    }
}
