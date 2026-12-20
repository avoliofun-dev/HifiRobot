package com.voliofun.companion.ui.screens

import android.content.Intent
import android.provider.Settings
import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.CheckCircle
import androidx.compose.material.icons.filled.Delete
import androidx.compose.material.icons.filled.LocationOn
import androidx.compose.material.icons.filled.Notifications
import androidx.compose.material.icons.filled.Phone
import androidx.compose.material.icons.filled.Refresh
import androidx.compose.material.icons.filled.Settings
import androidx.compose.material.icons.filled.Warning
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.voliofun.companion.ConnectionState
import com.voliofun.companion.RobotUiState
import com.voliofun.companion.companion.CompanionBus
import com.voliofun.companion.companion.CompanionUiState
import com.voliofun.companion.companion.NavigationAvailability
import com.voliofun.companion.ui.theme.*

private enum class DisplaySubTab(val label: String) {
    OVERVIEW("Ringkasan"),
    NOTIFICATIONS("Notifikasi"),
    NAVIGATION("Navigasi"),
    SETTINGS("Privasi")
}

private data class SupportedAppItem(
    val packageName: String,
    val label: String
)

private val supportedApps = listOf(
    SupportedAppItem("com.whatsapp", "WhatsApp"),
    SupportedAppItem("com.whatsapp.w4b", "WhatsApp Business"),
    SupportedAppItem("com.google.android.gm", "Gmail"),
    SupportedAppItem("com.instagram.android", "Instagram"),
    SupportedAppItem("org.telegram.messenger", "Telegram"),
    SupportedAppItem("com.facebook.katana", "Facebook"),
    SupportedAppItem("com.facebook.orca", "Messenger"),
    SupportedAppItem("com.google.android.youtube", "YouTube"),
    SupportedAppItem("com.zhiliaoapp.musically", "TikTok"),
    SupportedAppItem("com.google.android.apps.messaging", "SMS / Messages"),
    SupportedAppItem("com.google.android.apps.maps", "Google Maps"),
    SupportedAppItem("com.waze", "Waze")
)

@OptIn(ExperimentalLayoutApi::class)
@Composable
fun SmartDisplayScreen(
    robotState: RobotUiState,
    companionState: CompanionUiState,
    onRefreshAccess: () -> Unit,
    onSendBatteryNow: () -> Unit,
    onSendTimeNow: () -> Unit,
    onSendTestNotification: () -> Unit,
    onSendTestNavigation: () -> Unit,
    onSendTestCall: () -> Unit
) {
    val context = LocalContext.current
    var subTab by remember { mutableStateOf(DisplaySubTab.OVERVIEW) }
    val isConnected = robotState.connectionState == ConnectionState.CONNECTED

    Column(
        verticalArrangement = Arrangement.spacedBy(12.dp),
        modifier = Modifier
            .fillMaxSize()
            .verticalScroll(rememberScrollState())
            .padding(16.dp)
    ) {
        FlowRow(
            horizontalArrangement = Arrangement.spacedBy(8.dp),
            verticalArrangement = Arrangement.spacedBy(8.dp),
            modifier = Modifier.fillMaxWidth()
        ) {
            DisplaySubTab.entries.forEach { tab ->
                FilterChip(
                    selected = subTab == tab,
                    onClick = { subTab = tab },
                    label = { Text(tab.label, fontSize = 12.sp, fontWeight = FontWeight.SemiBold) },
                    colors = FilterChipDefaults.filterChipColors(
                        selectedContainerColor = CyanMuted.copy(alpha = 0.25f),
                        selectedLabelColor = CyanAccent,
                        containerColor = SurfaceDark,
                        labelColor = TextSecondary
                    )
                )
            }
        }

        when (subTab) {
            DisplaySubTab.OVERVIEW -> {
                // Notification Access Status Card
                Card(
                    colors = CardDefaults.cardColors(containerColor = SurfaceDark),
                    border = BorderStroke(
                        1.dp,
                        if (companionState.notificationAccessEnabled) SuccessGreen.copy(alpha = 0.6f) else WarningAmber
                    ),
                    shape = RoundedCornerShape(16.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(modifier = Modifier.padding(16.dp)) {
                        Row(verticalAlignment = Alignment.CenterVertically) {
                            Icon(
                                imageVector = if (companionState.notificationAccessEnabled) {
                                    Icons.Default.CheckCircle
                                } else {
                                    Icons.Default.Warning
                                },
                                contentDescription = null,
                                tint = if (companionState.notificationAccessEnabled) SuccessGreen else WarningAmber
                            )
                            Spacer(Modifier.width(8.dp))
                            Text(
                                text = if (companionState.notificationAccessEnabled) {
                                    "Akses Notifikasi Aktif"
                                } else {
                                    "Akses Notifikasi Belum Diaktifkan"
                                },
                                color = TextPrimary,
                                fontWeight = FontWeight.Bold,
                                fontSize = 15.sp
                            )
                        }
                        Spacer(Modifier.height(6.dp))
                        Text(
                            text = if (companionState.notificationAccessEnabled) {
                                "Aplikasi siap meneruskan notifikasi, navigasi, dan panggilan ke VOLIOFUN_DISPLAY."
                            } else {
                                "Izinkan akses notifikasi di Pengaturan Android agar pesan WhatsApp, Gmail, dan navigasi bisa diteruskan."
                            },
                            color = TextSecondary,
                            fontSize = 12.sp
                        )
                        Spacer(Modifier.height(10.dp))
                        Row(horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                            Button(
                                onClick = {
                                    context.startActivity(
                                        Intent(Settings.ACTION_NOTIFICATION_LISTENER_SETTINGS)
                                            .addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
                                    )
                                },
                                colors = ButtonDefaults.buttonColors(containerColor = CyanAccent)
                            ) {
                                Text("Buka Izin Notifikasi", color = BgDark, fontWeight = FontWeight.Bold, fontSize = 12.sp)
                            }
                            OutlinedButton(
                                onClick = onRefreshAccess,
                                border = BorderStroke(1.dp, BorderDark)
                            ) {
                                Icon(Icons.Default.Refresh, contentDescription = null, tint = CyanAccent, modifier = Modifier.size(16.dp))
                                Spacer(Modifier.width(4.dp))
                                Text("Cek", color = TextPrimary, fontSize = 12.sp)
                            }
                        }
                    }
                }

                // Smartphone Telemetry Card
                Card(
                    colors = CardDefaults.cardColors(containerColor = SurfaceDark),
                    border = BorderStroke(1.dp, BorderDark),
                    shape = RoundedCornerShape(16.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(
                        verticalArrangement = Arrangement.spacedBy(8.dp),
                        modifier = Modifier.padding(16.dp)
                    ) {
                        Text(
                            text = "Status Smartphone & Display",
                            color = CyanAccent,
                            fontWeight = FontWeight.Bold,
                            fontSize = 15.sp
                        )
                        StatusRow(
                            "Baterai HP",
                            if (companionState.batteryLevel >= 0) {
                                "${companionState.batteryLevel}% (${if (companionState.batteryCharging) "Mengisi" else "Tidak mengisi"})"
                            } else {
                                "Membaca..."
                            }
                        )
                        StatusRow("Wi-Fi HP", if (companionState.wifiConnected) "Terhubung" else "Tidak terhubung")
                        StatusRow("Notifikasi Diteruskan", "${companionState.forwardedCount} pesan")
                        StatusRow(
                            "Perangkat Display",
                            robotState.connectedRobotName ?: robotState.savedRobotName ?: "VOLIOFUN_DISPLAY"
                        )
                    }
                }

                // Quick Test JSON Card
                Card(
                    colors = CardDefaults.cardColors(containerColor = SurfaceDark),
                    border = BorderStroke(1.dp, BorderDark),
                    shape = RoundedCornerShape(16.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(modifier = Modifier.padding(16.dp)) {
                        Text(
                            text = "Uji Kirim JSON ke ESP32",
                            color = CyanAccent,
                            fontWeight = FontWeight.Bold,
                            fontSize = 15.sp
                        )
                        Spacer(Modifier.height(10.dp))
                        FlowRow(
                            horizontalArrangement = Arrangement.spacedBy(8.dp),
                            verticalArrangement = Arrangement.spacedBy(8.dp),
                            modifier = Modifier.fillMaxWidth()
                        ) {
                            OutlinedButton(onClick = onSendBatteryNow, enabled = isConnected) {
                                Text("Kirim Baterai", fontSize = 12.sp)
                            }
                            OutlinedButton(onClick = onSendTimeNow, enabled = isConnected) {
                                Text("Sinkron Waktu", fontSize = 12.sp)
                            }
                            OutlinedButton(onClick = onSendTestNotification, enabled = isConnected) {
                                Icon(Icons.Default.Notifications, contentDescription = null, modifier = Modifier.size(16.dp))
                                Spacer(Modifier.width(4.dp))
                                Text("Tes Notifikasi", fontSize = 12.sp)
                            }
                            OutlinedButton(onClick = onSendTestNavigation, enabled = isConnected) {
                                Icon(Icons.Default.LocationOn, contentDescription = null, modifier = Modifier.size(16.dp))
                                Spacer(Modifier.width(4.dp))
                                Text("Tes Navigasi", fontSize = 12.sp)
                            }
                            OutlinedButton(onClick = onSendTestCall, enabled = isConnected) {
                                Icon(Icons.Default.Phone, contentDescription = null, modifier = Modifier.size(16.dp))
                                Spacer(Modifier.width(4.dp))
                                Text("Tes Panggilan", fontSize = 12.sp)
                            }
                        }
                    }
                }
            }

            DisplaySubTab.NOTIFICATIONS -> {
                // Master Switch
                Card(
                    colors = CardDefaults.cardColors(containerColor = SurfaceDark),
                    border = BorderStroke(1.dp, BorderDark),
                    shape = RoundedCornerShape(16.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(modifier = Modifier.padding(16.dp)) {
                        Row(
                            verticalAlignment = Alignment.CenterVertically,
                            horizontalArrangement = Arrangement.SpaceBetween,
                            modifier = Modifier.fillMaxWidth()
                        ) {
                            Column(modifier = Modifier.weight(1f)) {
                                Text("Teruskan Notifikasi", color = TextPrimary, fontWeight = FontWeight.Bold, fontSize = 15.sp)
                                Text("Sakelar utama penerusan notifikasi ke ESP32", color = TextSecondary, fontSize = 12.sp)
                            }
                            Switch(
                                checked = companionState.masterForwardingEnabled,
                                onCheckedChange = { CompanionBus.setMasterForwarding(it) }
                            )
                        }
                        Spacer(Modifier.height(8.dp))
                        Row(
                            verticalAlignment = Alignment.CenterVertically,
                            horizontalArrangement = Arrangement.SpaceBetween,
                            modifier = Modifier.fillMaxWidth()
                        ) {
                            Column(modifier = Modifier.weight(1f)) {
                                Text("Teruskan Panggilan Masuk", color = TextPrimary, fontWeight = FontWeight.SemiBold, fontSize = 14.sp)
                                Text("Kirim nama penelepon saat ada panggilan", color = TextSecondary, fontSize = 12.sp)
                            }
                            Switch(
                                checked = companionState.callForwardingEnabled,
                                onCheckedChange = { CompanionBus.setCallForwarding(it) }
                            )
                        }
                    }
                }

                // Per-app allowlist
                Card(
                    colors = CardDefaults.cardColors(containerColor = SurfaceDark),
                    border = BorderStroke(1.dp, BorderDark),
                    shape = RoundedCornerShape(16.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(modifier = Modifier.padding(16.dp)) {
                        Text("Filter Aplikasi", color = CyanAccent, fontWeight = FontWeight.Bold, fontSize = 15.sp)
                        Spacer(Modifier.height(8.dp))
                        supportedApps.forEach { app ->
                            val enabled = app.packageName in companionState.allowedPackages
                            Row(
                                verticalAlignment = Alignment.CenterVertically,
                                horizontalArrangement = Arrangement.SpaceBetween,
                                modifier = Modifier
                                    .fillMaxWidth()
                                    .padding(vertical = 4.dp)
                            ) {
                                Column(modifier = Modifier.weight(1f)) {
                                    Text(app.label, color = TextPrimary, fontSize = 14.sp, fontWeight = FontWeight.Medium)
                                    Text(app.packageName, color = TextSecondary, fontSize = 11.sp)
                                }
                                Switch(
                                    checked = enabled,
                                    onCheckedChange = { CompanionBus.togglePackageAllowed(app.packageName, it) }
                                )
                            }
                        }
                    }
                }

                // Recent forwarded preview (in-memory only)
                Card(
                    colors = CardDefaults.cardColors(containerColor = SurfaceDark),
                    border = BorderStroke(1.dp, BorderDark),
                    shape = RoundedCornerShape(16.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(modifier = Modifier.padding(16.dp)) {
                        Row(
                            verticalAlignment = Alignment.CenterVertically,
                            horizontalArrangement = Arrangement.SpaceBetween,
                            modifier = Modifier.fillMaxWidth()
                        ) {
                            Text("Pratinjau Riwayat (Sementara)", color = CyanAccent, fontWeight = FontWeight.Bold, fontSize = 15.sp)
                            TextButton(onClick = { CompanionBus.clearHistory() }) {
                                Icon(Icons.Default.Delete, contentDescription = null, tint = EstopRed, modifier = Modifier.size(16.dp))
                                Spacer(Modifier.width(4.dp))
                                Text("Bersihkan", color = EstopRed, fontSize = 12.sp)
                            }
                        }
                        if (companionState.recentNotifications.isEmpty()) {
                            Text("Belum ada notifikasi yang diteruskan.", color = TextSecondary, fontSize = 12.sp)
                        } else {
                            companionState.recentNotifications.take(15).forEach { item ->
                                Surface(
                                    color = SurfaceVariantDark,
                                    shape = RoundedCornerShape(10.dp),
                                    modifier = Modifier
                                        .fillMaxWidth()
                                        .padding(vertical = 4.dp)
                                ) {
                                    Column(modifier = Modifier.padding(10.dp)) {
                                        Row(
                                            horizontalArrangement = Arrangement.SpaceBetween,
                                            modifier = Modifier.fillMaxWidth()
                                        ) {
                                            Text("${item.appName} • ${item.sender}", color = CyanAccent, fontWeight = FontWeight.Bold, fontSize = 12.sp)
                                            Text(item.timestamp, color = TextSecondary, fontSize = 11.sp)
                                        }
                                        Spacer(Modifier.height(2.dp))
                                        Text(item.message, color = TextPrimary, fontSize = 12.sp)
                                    }
                                }
                            }
                        }
                    }
                }
            }

            DisplaySubTab.NAVIGATION -> {
                val nav = companionState.navigationState
                Card(
                    colors = CardDefaults.cardColors(containerColor = SurfaceDark),
                    border = BorderStroke(1.dp, BorderDark),
                    shape = RoundedCornerShape(16.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(
                        verticalArrangement = Arrangement.spacedBy(10.dp),
                        modifier = Modifier.padding(16.dp)
                    ) {
                        Row(
                            verticalAlignment = Alignment.CenterVertically,
                            horizontalArrangement = Arrangement.SpaceBetween,
                            modifier = Modifier.fillMaxWidth()
                        ) {
                            Column(modifier = Modifier.weight(1f)) {
                                Text("Teruskan Navigasi", color = CyanAccent, fontWeight = FontWeight.Bold, fontSize = 15.sp)
                                Text("Ekstrak arah dari notifikasi Google Maps / Waze", color = TextSecondary, fontSize = 12.sp)
                            }
                            Switch(
                                checked = companionState.navigationForwardingEnabled,
                                onCheckedChange = { CompanionBus.setNavigationForwarding(it) }
                            )
                        }

                        HorizontalDivider(color = BorderDark)

                        StatusRow(
                            "Ketersediaan Data",
                            when (nav.availability) {
                                NavigationAvailability.ACTIVE -> "Tersedia (Aktif)"
                                NavigationAvailability.UNAVAILABLE -> "Tidak Diekspos Aplikasi Peta"
                                NavigationAvailability.INACTIVE -> "Tidak Aktif"
                            }
                        )
                        StatusRow("Arah Saat Ini", nav.direction.wireValue)
                        StatusRow("Jarak", nav.distance.ifBlank { "-" })
                        StatusRow("Sumber", nav.sourceApp.ifBlank { "-" })
                        Text(nav.statusMessage, color = TextSecondary, fontSize = 12.sp)
                    }
                }
            }

            DisplaySubTab.SETTINGS -> {
                Card(
                    colors = CardDefaults.cardColors(containerColor = SurfaceDark),
                    border = BorderStroke(1.dp, BorderDark),
                    shape = RoundedCornerShape(16.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(
                        verticalArrangement = Arrangement.spacedBy(12.dp),
                        modifier = Modifier.padding(16.dp)
                    ) {
                        Row(verticalAlignment = Alignment.CenterVertically) {
                            Icon(Icons.Default.Settings, contentDescription = null, tint = CyanAccent)
                            Spacer(Modifier.width(8.dp))
                            Text("Privasi & Pengaturan Display", color = CyanAccent, fontWeight = FontWeight.Bold, fontSize = 15.sp)
                        }

                        Row(
                            verticalAlignment = Alignment.CenterVertically,
                            horizontalArrangement = Arrangement.SpaceBetween,
                            modifier = Modifier.fillMaxWidth()
                        ) {
                            Column(modifier = Modifier.weight(1f)) {
                                Text("Sembunyikan Isi Pesan", color = TextPrimary, fontWeight = FontWeight.Medium, fontSize = 14.sp)
                                Text("Hanya tampilkan nama pengirim di layar ESP32", color = TextSecondary, fontSize = 12.sp)
                            }
                            Switch(
                                checked = companionState.hideMessagePreview,
                                onCheckedChange = { CompanionBus.setHideMessagePreview(it) }
                            )
                        }

                        Row(
                            verticalAlignment = Alignment.CenterVertically,
                            horizontalArrangement = Arrangement.SpaceBetween,
                            modifier = Modifier.fillMaxWidth()
                        ) {
                            Column(modifier = Modifier.weight(1f)) {
                                Text("Filter Notifikasi Sensitif", color = TextPrimary, fontWeight = FontWeight.Medium, fontSize = 14.sp)
                                Text("Saring OTP, PIN, kata sandi, dan notifikasi rahasia", color = TextSecondary, fontSize = 12.sp)
                            }
                            Switch(
                                checked = companionState.filterSensitiveNotifications,
                                onCheckedChange = { CompanionBus.setFilterSensitive(it) }
                            )
                        }

                        Column {
                            Text(
                                text = "Panjang Teks Maksimum: ${companionState.maxTextLength} karakter",
                                color = TextPrimary,
                                fontSize = 13.sp,
                                fontWeight = FontWeight.Medium
                            )
                            Slider(
                                value = companionState.maxTextLength.toFloat(),
                                onValueChange = { CompanionBus.setMaxTextLength(it.toInt()) },
                                valueRange = 40f..240f,
                                colors = SliderDefaults.colors(thumbColor = CyanAccent, activeTrackColor = CyanAccent)
                            )
                        }

                        Column {
                            Text(
                                text = "Interval Update Baterai: ${companionState.batteryIntervalSec} detik",
                                color = TextPrimary,
                                fontSize = 13.sp,
                                fontWeight = FontWeight.Medium
                            )
                            Slider(
                                value = companionState.batteryIntervalSec.toFloat(),
                                onValueChange = { CompanionBus.setBatteryIntervalSec(it.toInt()) },
                                valueRange = 15f..180f,
                                colors = SliderDefaults.colors(thumbColor = CyanAccent, activeTrackColor = CyanAccent)
                            )
                        }

                        OutlinedButton(
                            onClick = { CompanionBus.clearHistory() },
                            border = BorderStroke(1.dp, EstopRed),
                            modifier = Modifier.fillMaxWidth()
                        ) {
                            Text("Hapus Data Sementara", color = EstopRed, fontWeight = FontWeight.Bold)
                        }
                    }
                }
            }
        }
    }
}

@Composable
private fun StatusRow(label: String, value: String) {
    Row(
        horizontalArrangement = Arrangement.SpaceBetween,
        modifier = Modifier.fillMaxWidth()
    ) {
        Text(label, color = TextSecondary, fontSize = 13.sp)
        Text(value, color = TextPrimary, fontSize = 13.sp, fontWeight = FontWeight.SemiBold)
    }
}
