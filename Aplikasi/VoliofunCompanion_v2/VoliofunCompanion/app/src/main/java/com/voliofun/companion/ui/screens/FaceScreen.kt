package com.voliofun.companion.ui.screens

import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.Home
import androidx.compose.material.icons.filled.Info
import androidx.compose.material3.*
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.voliofun.companion.ConnectionState
import com.voliofun.companion.RobotUiState
import com.voliofun.companion.ui.theme.*

private data class FaceExpression(val label: String, val command: String, val emoji: String)

private val faceExpressions = listOf(
    FaceExpression("Normal", "normal", "😐"),
    FaceExpression("Mikir", "mikir", "🤔"),
    FaceExpression("Maaf", "maaf", "😔"),
    FaceExpression("Kedip", "kedip", "😉"),
    FaceExpression("Ngantuk", "ngantuk", "😪"),
    FaceExpression("Senang", "senang", "😄"),
    FaceExpression("Kaget", "kaget", "😲"),
    FaceExpression("Tidur", "tidur", "😴"),
    FaceExpression("Makasih", "makasih", "🥰"),
    FaceExpression("Marah", "marah", "😠")
)

private val eyeDirections = listOf(
    "Kiri" to "lookleft",
    "Tengah" to "center",
    "Kanan" to "lookright",
    "Idle" to "idle"
)

@Composable
fun FaceScreen(
    state: RobotUiState,
    onSendCommand: (String, String) -> Unit,
    onShowHomeFace: () -> Unit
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
        Surface(
            color = Color(0xFF1F1A12),
            border = BorderStroke(1.dp, WarningAmber.copy(alpha = 0.5f)),
            shape = RoundedCornerShape(12.dp),
            modifier = Modifier.fillMaxWidth()
        ) {
            Row(
                verticalAlignment = Alignment.CenterVertically,
                modifier = Modifier.padding(10.dp)
            ) {
                Icon(Icons.Default.Info, contentDescription = null, tint = WarningAmber, modifier = Modifier.size(16.dp))
                Spacer(Modifier.width(8.dp))
                Text(
                    text = "Di mode AI, mengganti ekspresi wajah dapat menggerakkan servo.",
                    color = TextSecondary,
                    fontSize = 12.sp
                )
            }
        }

        Text(
            text = "Pilih Ekspresi Wajah",
            color = CyanAccent,
            fontWeight = FontWeight.Bold,
            fontSize = 15.sp
        )

        faceExpressions.chunked(2).forEach { rowItems ->
            Row(
                horizontalArrangement = Arrangement.spacedBy(10.dp),
                modifier = Modifier.fillMaxWidth()
            ) {
                rowItems.forEach { face ->
                    Card(
                        colors = CardDefaults.cardColors(
                            containerColor = if (isConnected) SurfaceDark else SurfaceDark.copy(alpha = 0.5f)
                        ),
                        border = BorderStroke(1.dp, if (isConnected) BorderDark else BorderDark.copy(alpha = 0.4f)),
                        shape = RoundedCornerShape(14.dp),
                        modifier = Modifier
                            .weight(1f)
                            .clickable(enabled = isConnected) {
                                haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                                onSendCommand(face.command, "Wajah: ${face.label}")
                            }
                    ) {
                        Row(
                            verticalAlignment = Alignment.CenterVertically,
                            modifier = Modifier.padding(horizontal = 14.dp, vertical = 14.dp)
                        ) {
                            Text(
                                text = face.emoji,
                                fontSize = 22.sp
                            )
                            Spacer(Modifier.width(10.dp))
                            Text(
                                text = face.label,
                                color = if (isConnected) TextPrimary else TextSecondary,
                                fontWeight = FontWeight.SemiBold,
                                fontSize = 14.sp
                            )
                        }
                    }
                }
            }
        }

        Card(
            colors = CardDefaults.cardColors(containerColor = SurfaceDark),
            border = BorderStroke(1.dp, BorderDark),
            shape = RoundedCornerShape(16.dp),
            modifier = Modifier.fillMaxWidth()
        ) {
            Column(modifier = Modifier.padding(16.dp)) {
                Text(
                    text = "Arah Mata",
                    color = CyanAccent,
                    fontWeight = FontWeight.Bold,
                    fontSize = 15.sp
                )
                Spacer(Modifier.height(10.dp))
                Row(
                    horizontalArrangement = Arrangement.spacedBy(8.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    eyeDirections.forEach { (label, cmd) ->
                        FilledTonalButton(
                            onClick = {
                                haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                                onSendCommand(cmd, "Mata: $label")
                            },
                            enabled = isConnected,
                            contentPadding = PaddingValues(horizontal = 8.dp, vertical = 8.dp),
                            shape = RoundedCornerShape(10.dp),
                            modifier = Modifier.weight(1f)
                        ) {
                            Text(label, fontSize = 12.sp)
                        }
                    }
                }
            }
        }

        Button(
            onClick = {
                haptic.performHapticFeedback(HapticFeedbackType.TextHandleMove)
                onShowHomeFace()
            },
            enabled = isConnected,
            shape = RoundedCornerShape(12.dp),
            modifier = Modifier
                .fillMaxWidth()
                .height(48.dp)
        ) {
            Icon(Icons.Default.Home, contentDescription = null)
            Spacer(Modifier.width(8.dp))
            Text("Tampilkan Wajah (Home)", fontWeight = FontWeight.Bold)
        }
    }
}
