package com.voliofun.companion.ui.screens

import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.Canvas
import androidx.compose.foundation.gestures.awaitEachGesture
import androidx.compose.foundation.gestures.awaitFirstDown
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.Build
import androidx.compose.material.icons.filled.Warning
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.voliofun.companion.ConnectionState
import com.voliofun.companion.RobotUiState
import com.voliofun.companion.ui.components.ResponseCard
import com.voliofun.companion.ui.theme.*
import kotlin.math.hypot
import kotlin.math.roundToInt

private data class MotionPreset(val label: String, val command: String)

private val motionPresets = listOf(
    MotionPreset("Melambai", "do wave"),
    MotionPreset("Mengangguk", "do nod"),
    MotionPreset("Menggeleng", "do shake"),
    MotionPreset("Menyapu", "do sweep"),
    MotionPreset("Mengintip", "do peek"),
    MotionPreset("Menunduk", "do droop"),
    MotionPreset("Berpikir", "do think")
)

@OptIn(ExperimentalLayoutApi::class)
@Composable
fun MotionScreen(
    state: RobotUiState,
    onSendCommand: (String, String) -> Unit,
    onSendCommandPair: (String, String, String) -> Unit,
    onServoSliderChange: (Float) -> Unit,
    onJoystickMove: (Int, Int) -> Unit,
    onJoystickRelease: () -> Unit,
    onMotorStop: () -> Unit
) {
    val haptic = LocalHapticFeedback.current
    val isConnected = state.connectionState == ConnectionState.CONNECTED

    Column(
        verticalArrangement = Arrangement.spacedBy(12.dp),
        modifier = Modifier
            .fillMaxSize()
            .verticalScroll(rememberScrollState())
            .padding(16.dp)
    ) {
        // Menu 15: Roda (Joystick Virtual & Motor)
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
                        text = "Roda & Penggerak",
                        color = CyanAccent,
                        fontWeight = FontWeight.Bold,
                        fontSize = 15.sp
                    )
                    Row(verticalAlignment = Alignment.CenterVertically) {
                        Text(
                            text = "Aktifkan roda",
                            color = TextSecondary,
                            fontSize = 12.sp
                        )
                        Spacer(Modifier.width(8.dp))
                        Switch(
                            checked = state.motorEnabled,
                            enabled = isConnected,
                            onCheckedChange = { on ->
                                haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                                onSendCommand(
                                    if (on) "motoron" else "motoroff",
                                    if (on) "Aktifkan Roda" else "Matikan Roda"
                                )
                            }
                        )
                    }
                }

                Spacer(Modifier.height(10.dp))
                VirtualJoystick(
                    enabled = isConnected && state.motorEnabled,
                    onMove = onJoystickMove,
                    onRelease = onJoystickRelease
                )

                Spacer(Modifier.height(10.dp))
                Button(
                    onClick = {
                        haptic.performHapticFeedback(HapticFeedbackType.LongPress)
                        onMotorStop()
                    },
                    enabled = isConnected,
                    colors = ButtonDefaults.buttonColors(
                        containerColor = WarningAmber,
                        contentColor = Color.Black
                    ),
                    shape = RoundedCornerShape(12.dp),
                    modifier = Modifier
                        .fillMaxWidth()
                        .height(48.dp)
                ) {
                    Icon(Icons.Default.Warning, contentDescription = null, modifier = Modifier.size(20.dp))
                    Spacer(Modifier.width(8.dp))
                    Text("BERHENTI (motorstop)", fontWeight = FontWeight.ExtraBold, fontSize = 15.sp)
                }

                Spacer(Modifier.height(8.dp))
                OutlinedButton(
                    onClick = {
                        haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                        onSendCommand("motor", "Status Roda")
                    },
                    enabled = isConnected,
                    border = BorderStroke(1.dp, BorderDark),
                    shape = RoundedCornerShape(10.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Text("Cek Status Roda (motor)", color = if (isConnected) TextPrimary else TextSecondary)
                }

                Spacer(Modifier.height(6.dp))
                Text(
                    text = "Petunjuk: Aktifkan roda ditolak saat E-STOP. Batas kecepatan dan pembalikan arah roda hanya dapat diatur melalui USB.",
                    color = TextSecondary,
                    fontSize = 11.sp,
                    lineHeight = 15.sp
                )
            }
        }

        // Menu 2: Test Gerakan
        Card(
            colors = CardDefaults.cardColors(containerColor = SurfaceDark),
            border = BorderStroke(1.dp, BorderDark),
            shape = RoundedCornerShape(16.dp),
            modifier = Modifier.fillMaxWidth()
        ) {
            Column(modifier = Modifier.padding(16.dp)) {
                Text(
                    text = "Test Gerakan",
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
                    motionPresets.forEach { preset ->
                        FilledTonalButton(
                            onClick = {
                                haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                                onSendCommand(preset.command, preset.label)
                            },
                            enabled = isConnected,
                            shape = RoundedCornerShape(10.dp)
                        ) {
                            Text(preset.label)
                        }
                    }
                }
            }
        }

        // Menu 3: Kontrol Manual (Pengganti Stik Analog)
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
                        text = "Kontrol Manual Servo",
                        color = CyanAccent,
                        fontWeight = FontWeight.Bold,
                        fontSize = 15.sp
                    )
                    Text(
                        text = "Posisi: ${state.servoPosition.roundToInt()}",
                        color = TextPrimary,
                        fontWeight = FontWeight.Bold,
                        fontSize = 13.sp
                    )
                }

                Spacer(Modifier.height(6.dp))
                Text(
                    text = "Batas aktif: ${state.servoMin.roundToInt()} - ${state.servoMax.roundToInt()} (maks 1 kiriman / 100 ms)",
                    color = TextSecondary,
                    fontSize = 12.sp
                )

                Spacer(Modifier.height(8.dp))
                Slider(
                    value = state.servoPosition.coerceIn(state.servoMin, state.servoMax),
                    onValueChange = onServoSliderChange,
                    valueRange = state.servoMin..state.servoMax,
                    enabled = isConnected
                )

                Spacer(Modifier.height(8.dp))
                Row(
                    horizontalArrangement = Arrangement.spacedBy(8.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Button(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommand("servo center", "Servo Tengah")
                        },
                        enabled = isConnected,
                        modifier = Modifier.weight(1f),
                        shape = RoundedCornerShape(10.dp)
                    ) {
                        Text("Tengah")
                    }
                    FilledTonalButton(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommand("servoon", "Servo ON")
                        },
                        enabled = isConnected,
                        modifier = Modifier.weight(1f),
                        shape = RoundedCornerShape(10.dp)
                    ) {
                        Text("Servo ON")
                    }
                    OutlinedButton(
                        onClick = {
                            haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                            onSendCommand("servooff", "Servo OFF")
                        },
                        enabled = isConnected,
                        border = BorderStroke(1.dp, BorderDark),
                        modifier = Modifier.weight(1f),
                        shape = RoundedCornerShape(10.dp)
                    ) {
                        Text("Servo OFF", color = TextPrimary)
                    }
                }
            }
        }

        // Menu 5: Status Servo
        Card(
            colors = CardDefaults.cardColors(containerColor = SurfaceDark),
            border = BorderStroke(1.dp, BorderDark),
            shape = RoundedCornerShape(16.dp),
            modifier = Modifier.fillMaxWidth()
        ) {
            Column(modifier = Modifier.padding(16.dp)) {
                Text(
                    text = "Status Servo",
                    color = CyanAccent,
                    fontWeight = FontWeight.Bold,
                    fontSize = 15.sp
                )
                Spacer(Modifier.height(6.dp))
                Text(
                    text = "Mengirim 'status' & 'page status' sekaligus memperbarui batas slider servo dari baris 'batas'.",
                    color = TextSecondary,
                    fontSize = 12.sp
                )
                Spacer(Modifier.height(10.dp))
                Button(
                    onClick = {
                        haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                        onSendCommandPair("status", "page status", "Status Servo")
                    },
                    enabled = isConnected,
                    shape = RoundedCornerShape(10.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Icon(Icons.Default.Build, contentDescription = null, modifier = Modifier.size(18.dp))
                    Spacer(Modifier.width(8.dp))
                    Text("Cek Status Servo")
                }
            }
        }

        ResponseCard(
            title = state.latestResponseTitle,
            lines = state.latestResponseLines
        )
    }
}

@Composable
private fun VirtualJoystick(
    enabled: Boolean,
    onMove: (Int, Int) -> Unit,
    onRelease: () -> Unit
) {
    var knobOffset by remember { mutableStateOf(Offset.Zero) }
    var currentX by remember { mutableIntStateOf(0) }
    var currentY by remember { mutableIntStateOf(0) }

    Column(
        horizontalAlignment = Alignment.CenterHorizontally,
        modifier = Modifier.fillMaxWidth()
    ) {
        Text(
            text = if (enabled) "X (Belok): $currentX   |   Y (Maju/Mundur): $currentY"
            else "Aktifkan roda untuk memakai joystick",
            color = if (enabled) TextPrimary else TextSecondary,
            fontSize = 12.sp,
            fontWeight = FontWeight.Medium
        )
        Spacer(Modifier.height(10.dp))
        Box(
            contentAlignment = Alignment.Center,
            modifier = Modifier.size(190.dp)
        ) {
            Canvas(
                modifier = Modifier
                    .fillMaxSize()
                    .pointerInput(enabled) {
                        if (!enabled) {
                            knobOffset = Offset.Zero
                            currentX = 0
                            currentY = 0
                            return@pointerInput
                        }
                        awaitEachGesture {
                            val down = awaitFirstDown(requireUnconsumed = false)
                            val center = Offset(size.width / 2f, size.height / 2f)
                            val maxRadius = (size.width / 2f) * 0.72f

                            fun updateFrom(pos: Offset) {
                                val dx = pos.x - center.x
                                val dy = pos.y - center.y
                                val dist = hypot(dx, dy)
                                val clamped = if (dist > maxRadius && dist > 0f) {
                                    val scale = maxRadius / dist
                                    Offset(dx * scale, dy * scale)
                                } else {
                                    Offset(dx, dy)
                                }
                                knobOffset = clamped
                                val nx = ((clamped.x / maxRadius) * 100f).roundToInt().coerceIn(-100, 100)
                                val ny = ((-clamped.y / maxRadius) * 100f).roundToInt().coerceIn(-100, 100)
                                currentX = nx
                                currentY = ny
                                onMove(nx, ny)
                            }

                            updateFrom(down.position)
                            var pointerId = down.id
                            while (true) {
                                val event = awaitPointerEvent()
                                val change = event.changes.firstOrNull { it.id == pointerId }
                                    ?: event.changes.firstOrNull()
                                if (change == null || !change.pressed) {
                                    break
                                }
                                pointerId = change.id
                                change.consume()
                                updateFrom(change.position)
                            }
                            knobOffset = Offset.Zero
                            currentX = 0
                            currentY = 0
                            onRelease()
                        }
                    }
            ) {
                val center = Offset(size.width / 2f, size.height / 2f)
                val outerRadius = size.minDimension / 2f - 4f
                val knobRadius = outerRadius * 0.30f

                drawCircle(
                    color = SurfaceVariantDark,
                    radius = outerRadius,
                    center = center
                )
                drawCircle(
                    color = if (enabled) CyanMuted else BorderDark,
                    radius = outerRadius,
                    center = center,
                    style = Stroke(width = 3f)
                )
                drawLine(
                    color = BorderDark,
                    start = Offset(center.x - outerRadius * 0.75f, center.y),
                    end = Offset(center.x + outerRadius * 0.75f, center.y),
                    strokeWidth = 2f
                )
                drawLine(
                    color = BorderDark,
                    start = Offset(center.x, center.y - outerRadius * 0.75f),
                    end = Offset(center.x, center.y + outerRadius * 0.75f),
                    strokeWidth = 2f
                )
                drawCircle(
                    color = if (enabled) CyanAccent else TextSecondary.copy(alpha = 0.4f),
                    radius = knobRadius,
                    center = center + knobOffset
                )
            }
        }
    }
}
