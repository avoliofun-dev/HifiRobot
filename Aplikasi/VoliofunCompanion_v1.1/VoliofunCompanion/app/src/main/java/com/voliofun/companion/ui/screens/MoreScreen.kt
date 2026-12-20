package com.voliofun.companion.ui.screens

import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.filled.ArrowBack
import androidx.compose.material.icons.filled.Delete
import androidx.compose.material.icons.filled.Info
import androidx.compose.material.icons.filled.List
import androidx.compose.material.icons.filled.Notifications
import androidx.compose.material.icons.filled.Phone
import androidx.compose.material.icons.filled.PlayArrow
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.voliofun.companion.ConnectionState
import com.voliofun.companion.LogDirection
import com.voliofun.companion.LogEntry
import com.voliofun.companion.RobotUiState
import com.voliofun.companion.ui.components.ResponseCard
import com.voliofun.companion.ui.theme.*

private val karakterOptions = listOf(
    "ceria" to "Ceria",
    "penasaran" to "Penasaran",
    "semangat" to "Semangat",
    "kalem" to "Kalem",
    "auto" to "Auto"
)

private val sayPresets = listOf(
    "Halo!",
    "Apa kabar?",
    "Terima kasih",
    "Sampai jumpa",
    "Saya Narayan",
    "Siap melayani",
    "Mohon maaf",
    "Hati-hati ya"
)

@OptIn(ExperimentalLayoutApi::class)
@Composable
fun MoreScreen(
    state: RobotUiState,
    onSendCommand: (String, String) -> Unit,
    onSendCommandPair: (String, String, String) -> Unit,
    onOpenRawLogs: () -> Unit
) {
    val haptic = LocalHapticFeedback.current
    val isConnected = state.connectionState == ConnectionState.CONNECTED
    var showGuideDialog by remember { mutableStateOf(false) }

    Column(
        verticalArrangement = Arrangement.spacedBy(12.dp),
        modifier = Modifier
            .fillMaxSize()
            .verticalScroll(rememberScrollState())
            .padding(16.dp)
    ) {
        // Karakter & Spontanitas (Menu 14)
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
                    Column {
                        Text(
                            text = "Karakter & Spontanitas",
                            color = CyanAccent,
                            fontWeight = FontWeight.Bold,
                            fontSize = 15.sp
                        )
                        Text(
                            text = "Aktif: ${state.activeKarakter.uppercase()}",
                            color = TextPrimary,
                            fontSize = 12.sp,
                            fontWeight = FontWeight.Medium
                        )
                    }
                    OutlinedButton(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommand("karakter", "Karakter Aktif")
                        },
                        enabled = isConnected,
                        border = BorderStroke(1.dp, CyanMuted),
                        contentPadding = PaddingValues(horizontal = 12.dp, vertical = 4.dp),
                        modifier = Modifier.height(34.dp)
                    ) {
                        Text("Cek Aktif", color = if (isConnected) CyanAccent else TextSecondary, fontSize = 12.sp)
                    }
                }

                Spacer(Modifier.height(10.dp))
                FlowRow(
                    horizontalArrangement = Arrangement.spacedBy(8.dp),
                    verticalArrangement = Arrangement.spacedBy(8.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    karakterOptions.forEach { (cmd, label) ->
                        val selected = state.activeKarakter.equals(cmd, ignoreCase = true)
                        Button(
                            onClick = {
                                haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                                onSendCommand("karakter $cmd", "Karakter: $label")
                            },
                            enabled = isConnected,
                            colors = ButtonDefaults.buttonColors(
                                containerColor = if (selected) CyanAccent else SurfaceVariantDark,
                                contentColor = if (selected) androidx.compose.ui.graphics.Color(0xFF002429) else TextPrimary
                            ),
                            shape = RoundedCornerShape(10.dp),
                            contentPadding = PaddingValues(horizontal = 12.dp, vertical = 6.dp)
                        ) {
                            Text(label, fontSize = 12.sp, fontWeight = FontWeight.SemiBold)
                        }
                    }
                }

                Spacer(Modifier.height(10.dp))
                Row(
                    verticalAlignment = Alignment.CenterVertically,
                    horizontalArrangement = Arrangement.SpaceBetween,
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Text(
                        text = "Gerak & ekspresi spontan",
                        color = TextPrimary,
                        fontSize = 14.sp
                    )
                    Switch(
                        checked = state.spontanEnabled,
                        enabled = isConnected,
                        onCheckedChange = { on ->
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommand(if (on) "spontan on" else "spontan off", if (on) "Spontan ON" else "Spontan OFF")
                        }
                    )
                }
            }
        }

        // Suara (Menu 11)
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
                    Text(
                        text = "Suara & Ucapan",
                        color = CyanAccent,
                        fontWeight = FontWeight.Bold,
                        fontSize = 15.sp
                    )
                    Row(verticalAlignment = Alignment.CenterVertically) {
                        Text(
                            text = if (state.soundEnabled) "Suara ON" else "Suara OFF",
                            color = TextSecondary,
                            fontSize = 12.sp
                        )
                        Spacer(Modifier.width(8.dp))
                        Switch(
                            checked = state.soundEnabled,
                            enabled = isConnected,
                            onCheckedChange = { on ->
                                haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                                onSendCommand(if (on) "sound on" else "sound off", if (on) "Suara Aktif" else "Suara Nonaktif")
                            }
                        )
                    }
                }

                Spacer(Modifier.height(10.dp))
                Row(
                    horizontalArrangement = Arrangement.spacedBy(10.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Button(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommand("beep", "Beep")
                        },
                        enabled = isConnected,
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1f)
                    ) {
                        Icon(Icons.Default.Notifications, contentDescription = null, modifier = Modifier.size(18.dp))
                        Spacer(Modifier.width(6.dp))
                        Text("Beep")
                    }
                    FilledTonalButton(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommand("talk", "Talk")
                        },
                        enabled = isConnected,
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1f)
                    ) {
                        Icon(Icons.Default.PlayArrow, contentDescription = null, modifier = Modifier.size(18.dp))
                        Spacer(Modifier.width(6.dp))
                        Text("Talk")
                    }
                }

                Spacer(Modifier.height(12.dp))
                Text(
                    text = "Ucapkan (pilihan siap pakai):",
                    color = TextSecondary,
                    fontSize = 12.sp
                )
                Spacer(Modifier.height(8.dp))
                FlowRow(
                    horizontalArrangement = Arrangement.spacedBy(8.dp),
                    verticalArrangement = Arrangement.spacedBy(8.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    sayPresets.forEach { phrase ->
                        OutlinedButton(
                            onClick = {
                                haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                                onSendCommand("say $phrase", "Ucapkan: $phrase")
                            },
                            enabled = isConnected,
                            border = BorderStroke(1.dp, BorderDark),
                            shape = RoundedCornerShape(10.dp),
                            contentPadding = PaddingValues(horizontal = 12.dp, vertical = 6.dp)
                        ) {
                            Text(phrase, color = if (isConnected) TextPrimary else TextSecondary, fontSize = 12.sp)
                        }
                    }
                }
            }
        }

        // Diagnostik, Sensor & Halaman OLED (Menu 6, 8, 10, 12, 13)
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
                    text = "Sensor, Info & Layar OLED",
                    color = CyanAccent,
                    fontWeight = FontWeight.Bold,
                    fontSize = 15.sp
                )

                Row(horizontalArrangement = Arrangement.spacedBy(8.dp), modifier = Modifier.fillMaxWidth()) {
                    FilledTonalButton(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommandPair("imustatus", "page imu", "Sensor MPU6050")
                        },
                        enabled = isConnected,
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1f)
                    ) {
                        Text("Sensor MPU6050", fontSize = 12.sp)
                    }
                    FilledTonalButton(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommandPair("identity", "page identity", "Identitas Robot")
                        },
                        enabled = isConnected,
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1f)
                    ) {
                        Text("Identitas", fontSize = 12.sp)
                    }
                }

                Row(horizontalArrangement = Arrangement.spacedBy(8.dp), modifier = Modifier.fillMaxWidth()) {
                    FilledTonalButton(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommand("health", "Versi & Kesehatan")
                        },
                        enabled = isConnected,
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1f)
                    ) {
                        Text("Versi & Kesehatan", fontSize = 12.sp)
                    }
                    FilledTonalButton(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommandPair("time", "page clock", "Jam & Sholat")
                        },
                        enabled = isConnected,
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1f)
                    ) {
                        Text("Jam & Sholat", fontSize = 12.sp)
                    }
                }

                Button(
                    onClick = {
                        haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                        onSendCommand("page phone", "Info HP di OLED")
                    },
                    enabled = isConnected,
                    shape = RoundedCornerShape(10.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Icon(Icons.Default.Phone, contentDescription = null, modifier = Modifier.size(18.dp))
                    Spacer(Modifier.width(8.dp))
                    Text("Tampilkan Info HP di OLED")
                }
            }
        }

        // Panduan Tombol (Menu 9) & Log Mentah
        Row(
            horizontalArrangement = Arrangement.spacedBy(10.dp),
            modifier = Modifier.fillMaxWidth()
        ) {
            OutlinedButton(
                onClick = {
                    haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                    showGuideDialog = true
                },
                border = BorderStroke(1.dp, CyanMuted),
                shape = RoundedCornerShape(12.dp),
                modifier = Modifier.weight(1f)
            ) {
                Icon(Icons.Default.Info, contentDescription = null, tint = CyanAccent, modifier = Modifier.size(18.dp))
                Spacer(Modifier.width(6.dp))
                Text("Panduan Tombol", color = CyanAccent, fontSize = 12.sp)
            }

            OutlinedButton(
                onClick = {
                    haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                    onOpenRawLogs()
                },
                border = BorderStroke(1.dp, BorderDark),
                shape = RoundedCornerShape(12.dp),
                modifier = Modifier.weight(1f)
            ) {
                Icon(Icons.Default.List, contentDescription = null, tint = TextPrimary, modifier = Modifier.size(18.dp))
                Spacer(Modifier.width(6.dp))
                Text("Log Mentah (${state.rawLogs.size})", color = TextPrimary, fontSize = 12.sp)
            }
        }

        ResponseCard(
            title = state.latestResponseTitle,
            lines = state.latestResponseLines
        )
    }

    if (showGuideDialog) {
        AlertDialog(
            onDismissRequest = { showGuideDialog = false },
            containerColor = SurfaceDark,
            title = { Text("Panduan Tombol & Robot", color = TextPrimary, fontWeight = FontWeight.Bold) },
            text = {
                Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
                    Text(
                        text = "Tombol BOOT Fisik (ESP32):",
                        color = CyanAccent,
                        fontWeight = FontWeight.Bold,
                        fontSize = 13.sp
                    )
                    Text(
                        text = "• Tekan singkat: ganti halaman tampilan OLED.\n" +
                            "• Tahan 1,5 detik: aktifkan E-STOP darurat.",
                        color = TextPrimary,
                        fontSize = 13.sp
                    )
                    Spacer(Modifier.height(4.dp))
                    Text(
                        text = "Menu Aplikasi:",
                        color = CyanAccent,
                        fontWeight = FontWeight.Bold,
                        fontSize = 13.sp
                    )
                    Text(
                        text = "• Beranda: Koneksi Bluetooth, mode AI/MANUAL, Tampilkan wajah.\n" +
                            "• Gerak: Test gerakan preset, slider kontrol servo manual, status servo.\n" +
                            "• Wajah: Pilihan ekspresi wajah & arah mata.\n" +
                            "• GPS: Cek GPS, simpan/pergi ke lokasi, kunci area (geofence).\n" +
                            "• Lainnya: Suara, sensor MPU6050, identitas, kesehatan, jam & sholat, info HP, log mentah.\n" +
                            "• E-STOP (tombol merah di bawah): Hentikan darurat kapan saja. Reset hanya lewat USB (emergencyreset lalu servoon).",
                        color = TextSecondary,
                        fontSize = 12.sp,
                        lineHeight = 17.sp
                    )
                }
            },
            confirmButton = {
                Button(onClick = { showGuideDialog = false }) {
                    Text("Tutup")
                }
            }
        )
    }
}

@OptIn(ExperimentalMaterial3Api::class)
@Composable
fun RawLogScreen(
    logs: List<LogEntry>,
    onClear: () -> Unit,
    onBack: () -> Unit
) {
    Scaffold(
        containerColor = BgDark,
        topBar = {
            TopAppBar(
                title = { Text("Log Mentah Bluetooth", color = TextPrimary, fontWeight = FontWeight.Bold) },
                navigationIcon = {
                    IconButton(onClick = onBack) {
                        Icon(Icons.AutoMirrored.Filled.ArrowBack, contentDescription = "Kembali", tint = CyanAccent)
                    }
                },
                actions = {
                    IconButton(onClick = onClear) {
                        Icon(Icons.Default.Delete, contentDescription = "Bersihkan", tint = TextSecondary)
                    }
                },
                colors = TopAppBarDefaults.topAppBarColors(containerColor = SurfaceDark)
            )
        }
    ) { padding ->
        if (logs.isEmpty()) {
            Box(
                contentAlignment = Alignment.Center,
                modifier = Modifier
                    .fillMaxSize()
                    .padding(padding)
            ) {
                Text("Belum ada log komunikasi.", color = TextSecondary)
            }
        } else {
            LazyColumn(
                contentPadding = PaddingValues(12.dp),
                verticalArrangement = Arrangement.spacedBy(6.dp),
                modifier = Modifier
                    .fillMaxSize()
                    .padding(padding)
            ) {
                items(logs.asReversed()) { entry ->
                    val tagColor = when (entry.direction) {
                        LogDirection.TX -> CyanAccent
                        LogDirection.RX -> SuccessGreen
                        LogDirection.INFO -> WarningAmber
                    }
                    Surface(
                        color = SurfaceDark,
                        shape = RoundedCornerShape(8.dp),
                        border = BorderStroke(1.dp, BorderDark),
                        modifier = Modifier.fillMaxWidth()
                    ) {
                        Column(modifier = Modifier.padding(10.dp)) {
                            Text(
                                text = "[${entry.timestamp}] ${entry.direction.name}",
                                color = tagColor,
                                fontSize = 11.sp,
                                fontWeight = FontWeight.Bold,
                                fontFamily = FontFamily.Monospace
                            )
                            Spacer(Modifier.height(2.dp))
                            Text(
                                text = entry.text,
                                color = TextPrimary,
                                fontSize = 12.sp,
                                fontFamily = FontFamily.Monospace
                            )
                        }
                    }
                }
            }
        }
    }
}
