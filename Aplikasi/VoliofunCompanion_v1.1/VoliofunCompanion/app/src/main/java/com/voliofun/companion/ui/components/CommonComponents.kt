package com.voliofun.companion.ui.components

import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.background
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.Build
import androidx.compose.material.icons.filled.CheckCircle
import androidx.compose.material.icons.filled.PlayArrow
import androidx.compose.material.icons.filled.Refresh
import androidx.compose.material.icons.filled.Settings
import androidx.compose.material.icons.filled.Warning
import androidx.compose.material3.*
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.voliofun.companion.BluetoothDeviceItem
import com.voliofun.companion.ConnectionState
import com.voliofun.companion.RobotMode
import com.voliofun.companion.RobotUiState
import com.voliofun.companion.ui.theme.*

@Composable
fun TopStatusBar(
    state: RobotUiState,
    onSwitchRobot: () -> Unit,
    onQuickConnect: () -> Unit,
    compact: Boolean = false
) {
    val statusColor = when (state.connectionState) {
        ConnectionState.CONNECTED -> SuccessGreen
        ConnectionState.CONNECTING, ConnectionState.SCANNING -> WarningAmber
        ConnectionState.DISCONNECTED -> EstopRed
    }
    val statusIcon = when (state.connectionState) {
        ConnectionState.CONNECTED -> Icons.Default.CheckCircle
        ConnectionState.CONNECTING, ConnectionState.SCANNING -> Icons.Default.Refresh
        ConnectionState.DISCONNECTED -> Icons.Default.Settings
    }

    Surface(
        color = SurfaceDark,
        tonalElevation = 4.dp,
        modifier = Modifier.fillMaxWidth()
    ) {
        Column(
            modifier = Modifier
                .fillMaxWidth()
                .statusBarsPadding()
                .padding(horizontal = 16.dp, vertical = if (compact) 6.dp else 10.dp)
        ) {
            Row(
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.SpaceBetween,
                modifier = Modifier.fillMaxWidth()
            ) {
                Row(verticalAlignment = Alignment.CenterVertically) {
                    Text(
                        text = "VOLIOFUN",
                        color = CyanAccent,
                        fontWeight = FontWeight.ExtraBold,
                        fontSize = 18.sp,
                        letterSpacing = 1.5.sp
                    )
                    Spacer(Modifier.width(8.dp))
                    Surface(
                        color = SurfaceVariantDark,
                        shape = RoundedCornerShape(6.dp),
                        border = BorderStroke(1.dp, BorderDark)
                    ) {
                        Text(
                            text = "NARAYAN",
                            color = TextSecondary,
                            fontSize = 10.sp,
                            fontWeight = FontWeight.Bold,
                            modifier = Modifier.padding(horizontal = 6.dp, vertical = 2.dp)
                        )
                    }
                }

                Row(verticalAlignment = Alignment.CenterVertically) {
                    Surface(
                        color = SurfaceVariantDark,
                        shape = RoundedCornerShape(8.dp),
                        border = BorderStroke(
                            1.dp,
                            if (state.robotMode == RobotMode.MANUAL) WarningAmber else CyanMuted
                        )
                    ) {
                        Text(
                            text = "MODE: ${state.robotMode.label}",
                            color = if (state.robotMode == RobotMode.MANUAL) WarningAmber else CyanAccent,
                            fontSize = 11.sp,
                            fontWeight = FontWeight.Bold,
                            modifier = Modifier.padding(horizontal = 8.dp, vertical = 4.dp)
                        )
                    }
                    Spacer(Modifier.width(8.dp))
                    OutlinedButton(
                        onClick = onSwitchRobot,
                        contentPadding = PaddingValues(horizontal = 10.dp, vertical = 0.dp),
                        modifier = Modifier.height(30.dp),
                        border = BorderStroke(1.dp, BorderDark)
                    ) {
                        Icon(
                            imageVector = Icons.Default.Build,
                            contentDescription = "Ganti robot",
                            modifier = Modifier.size(16.dp),
                            tint = CyanAccent
                        )
                        Spacer(Modifier.width(4.dp))
                        Text("Ganti robot", fontSize = 11.sp, color = TextPrimary)
                    }
                }
            }

            if (!compact) {
                Spacer(Modifier.height(6.dp))
            } else {
                Spacer(Modifier.height(2.dp))
            }

            Row(
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.SpaceBetween,
                modifier = Modifier.fillMaxWidth()
            ) {
                Row(
                    verticalAlignment = Alignment.CenterVertically,
                    modifier = Modifier.weight(1f)
                ) {
                    Box(
                        modifier = Modifier
                            .size(10.dp)
                            .clip(CircleShape)
                            .background(statusColor)
                    )
                    Spacer(Modifier.width(8.dp))
                    Icon(
                        imageVector = statusIcon,
                        contentDescription = null,
                        tint = statusColor,
                        modifier = Modifier.size(16.dp)
                    )
                    Spacer(Modifier.width(6.dp))
                    Text(
                        text = state.statusText,
                        color = TextPrimary,
                        fontSize = 13.sp,
                        fontWeight = FontWeight.Medium,
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis
                    )
                }
                if (state.connectionState == ConnectionState.DISCONNECTED) {
                    TextButton(
                        onClick = onQuickConnect,
                        contentPadding = PaddingValues(horizontal = 8.dp, vertical = 0.dp),
                        modifier = Modifier.height(28.dp)
                    ) {
                        Text("Sambungkan", color = CyanAccent, fontSize = 12.sp, fontWeight = FontWeight.Bold)
                    }
                }
            }
        }
    }
}

@Composable
fun PersistentEstopBar(
    onEstop: () -> Unit,
    onEstart: () -> Unit,
    compact: Boolean = false
) {
    val haptic = LocalHapticFeedback.current
    val buttonHeight = if (compact) 42.dp else 48.dp
    Surface(
        color = BgDark,
        modifier = Modifier
            .fillMaxWidth()
            .padding(horizontal = 16.dp, vertical = if (compact) 4.dp else 6.dp)
    ) {
        Row(
            horizontalArrangement = Arrangement.spacedBy(10.dp),
            modifier = Modifier.fillMaxWidth()
        ) {
            Button(
                onClick = {
                    haptic.performHapticFeedback(HapticFeedbackType.LongPress)
                    onEstop()
                },
                colors = ButtonDefaults.buttonColors(
                    containerColor = EstopRed,
                    contentColor = Color.White
                ),
                shape = RoundedCornerShape(12.dp),
                contentPadding = PaddingValues(horizontal = 12.dp),
                modifier = Modifier
                    .weight(1f)
                    .height(buttonHeight)
            ) {
                Icon(
                    imageVector = Icons.Default.Warning,
                    contentDescription = "E-STOP",
                    modifier = Modifier.size(20.dp)
                )
                Spacer(Modifier.width(6.dp))
                Text(
                    text = "E-STOP",
                    fontWeight = FontWeight.ExtraBold,
                    fontSize = if (compact) 14.sp else 15.sp,
                    letterSpacing = 0.8.sp
                )
            }

            Button(
                onClick = {
                    haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                    onEstart()
                },
                colors = ButtonDefaults.buttonColors(
                    containerColor = SuccessGreen,
                    contentColor = Color.White
                ),
                shape = RoundedCornerShape(12.dp),
                contentPadding = PaddingValues(horizontal = 12.dp),
                modifier = Modifier
                    .weight(1f)
                    .height(buttonHeight)
            ) {
                Icon(
                    imageVector = Icons.Default.PlayArrow,
                    contentDescription = "E-START",
                    modifier = Modifier.size(20.dp)
                )
                Spacer(Modifier.width(6.dp))
                Text(
                    text = "E-START",
                    fontWeight = FontWeight.ExtraBold,
                    fontSize = if (compact) 14.sp else 15.sp,
                    letterSpacing = 0.8.sp
                )
            }
        }
    }
}

@Composable
fun ResponseCard(
    title: String,
    lines: List<String>,
    modifier: Modifier = Modifier,
    compact: Boolean = false
) {
    Card(
        colors = CardDefaults.cardColors(containerColor = SurfaceDark),
        border = BorderStroke(1.dp, BorderDark),
        shape = RoundedCornerShape(14.dp),
        modifier = modifier.fillMaxWidth()
    ) {
        Column(modifier = Modifier.padding(14.dp)) {
            Text(
                text = "Balasan: $title",
                color = CyanAccent,
                fontWeight = FontWeight.Bold,
                fontSize = 13.sp
            )
            if (!compact) {
                Spacer(Modifier.height(6.dp))
            } else {
                Spacer(Modifier.height(2.dp))
            }
            if (lines.isEmpty()) {
                Text(
                    text = "Belum ada balasan teks dari robot.",
                    color = TextSecondary,
                    fontSize = 12.sp
                )
            } else {
                Text(
                    text = lines.joinToString("\n"),
                    color = TextPrimary,
                    fontSize = 12.sp,
                    fontFamily = FontFamily.Monospace,
                    lineHeight = 17.sp
                )
            }
        }
    }
}

@Composable
fun EstopDialog(
    onDismiss: () -> Unit,
    onEstart: () -> Unit
) {
    AlertDialog(
        onDismissRequest = onDismiss,
        containerColor = SurfaceDark,
        title = {
            Row(verticalAlignment = Alignment.CenterVertically) {
                Icon(Icons.Default.Warning, contentDescription = null, tint = EstopRed)
                Spacer(Modifier.width(8.dp))
                Text("E-STOP Diaktifkan", color = TextPrimary, fontWeight = FontWeight.Bold)
            }
        },
        text = {
            Text(
                text = "Perintah 'estop' telah dikirim ke robot.\n\n" +
                    "Tekan E-START untuk mengirim perintah 'estart' agar robot aktif kembali, " +
                    "atau reset manual jika firmware memerlukan serial USB (emergencyreset / servoon).",
                color = TextPrimary,
                fontSize = 14.sp
            )
        },
        confirmButton = {
            Button(
                onClick = onEstart,
                colors = ButtonDefaults.buttonColors(containerColor = SuccessGreen)
            ) {
                Text("E-START", color = Color.White, fontWeight = FontWeight.Bold)
            }
        },
        dismissButton = {
            TextButton(onClick = onDismiss) {
                Text("Tutup", color = TextSecondary)
            }
        }
    )
}

@Composable
fun ManualDisconnectWarningDialog(onDismiss: () -> Unit) {
    AlertDialog(
        onDismissRequest = onDismiss,
        containerColor = SurfaceDark,
        title = {
            Row(verticalAlignment = Alignment.CenterVertically) {
                Icon(Icons.Default.Warning, contentDescription = null, tint = WarningAmber)
                Spacer(Modifier.width(8.dp))
                Text("Koneksi Putus di Mode MANUAL", color = TextPrimary, fontWeight = FontWeight.Bold)
            }
        },
        text = {
            Text(
                text = "Koneksi Bluetooth terputus saat robot berada di mode MANUAL. " +
                    "Firmware robot otomatis memicu E-STOP demi keamanan.\n\n" +
                    "Jika servo terkunci, reset dilakukan lewat USB (emergencyreset lalu servoon).",
                color = TextPrimary,
                fontSize = 14.sp
            )
        },
        confirmButton = {
            Button(onClick = onDismiss) {
                Text("Tutup")
            }
        }
    )
}

@Composable
fun RobotPickerDialog(
    devices: List<BluetoothDeviceItem>,
    savedMac: String?,
    onSelect: (BluetoothDeviceItem) -> Unit,
    onRescan: () -> Unit,
    onDismiss: () -> Unit
) {
    AlertDialog(
        onDismissRequest = onDismiss,
        containerColor = SurfaceDark,
        title = {
            Row(
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.SpaceBetween,
                modifier = Modifier.fillMaxWidth()
            ) {
                Text("Pilih Robot VOLIOFUN", color = TextPrimary, fontWeight = FontWeight.Bold)
                IconButton(onClick = onRescan) {
                    Icon(Icons.Default.Refresh, contentDescription = "Pindai ulang", tint = CyanAccent)
                }
            }
        },
        text = {
            if (devices.isEmpty()) {
                Text(
                    text = "Belum ada perangkat berawalan 'VOLIOFUN-' ditemukan. " +
                        "Pastikan robot menyala dan sudah dipasangkan (pair) di pengaturan Bluetooth.",
                    color = TextSecondary,
                    fontSize = 13.sp
                )
            } else {
                LazyColumn(
                    verticalArrangement = Arrangement.spacedBy(8.dp),
                    modifier = Modifier.heightIn(max = 280.dp)
                ) {
                    items(devices, key = { it.address }) { dev ->
                        val isLast = dev.address.equals(savedMac, ignoreCase = true)
                        Card(
                            colors = CardDefaults.cardColors(
                                containerColor = if (isLast) Color(0xFF0E2936) else SurfaceVariantDark
                            ),
                            border = BorderStroke(1.dp, if (isLast) CyanAccent else BorderDark),
                            modifier = Modifier
                                .fillMaxWidth()
                                .clickable { onSelect(dev) }
                        ) {
                            Column(modifier = Modifier.padding(12.dp)) {
                                Row(
                                    verticalAlignment = Alignment.CenterVertically,
                                    horizontalArrangement = Arrangement.SpaceBetween,
                                    modifier = Modifier.fillMaxWidth()
                                ) {
                                    Text(
                                        text = dev.name,
                                        color = TextPrimary,
                                        fontWeight = FontWeight.Bold,
                                        fontSize = 14.sp
                                    )
                                    if (isLast) {
                                        Text(
                                            text = "Terakhir",
                                            color = CyanAccent,
                                            fontSize = 11.sp,
                                            fontWeight = FontWeight.Bold
                                        )
                                    }
                                }
                                Spacer(Modifier.height(2.dp))
                                Text(
                                    text = "${dev.address} • ${if (dev.isPaired) "Terpasang" else "Ditemukan"}",
                                    color = TextSecondary,
                                    fontSize = 12.sp
                                )
                            }
                        }
                    }
                }
            }
        },
        confirmButton = {
            TextButton(onClick = onDismiss) {
                Text("Tutup", color = TextSecondary)
            }
        }
    )
}
