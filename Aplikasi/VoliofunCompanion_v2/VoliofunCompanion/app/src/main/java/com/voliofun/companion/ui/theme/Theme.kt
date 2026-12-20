package com.voliofun.companion.ui.theme

import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.darkColorScheme
import androidx.compose.runtime.Composable
import androidx.compose.ui.graphics.Color

val CyanAccent = Color(0xFF00E5FF)
val CyanMuted = Color(0xFF0891B2)
val BgDark = Color(0xFF0B0F14)
val SurfaceDark = Color(0xFF131B24)
val SurfaceVariantDark = Color(0xFF1C2733)
val BorderDark = Color(0xFF283546)
val EstopRed = Color(0xFFEF4444)
val EstopRedDark = Color(0xFF991B1B)
val SuccessGreen = Color(0xFF22C55E)
val WarningAmber = Color(0xFFF59E0B)
val TextPrimary = Color(0xFFF1F5F9)
val TextSecondary = Color(0xFF94A3B8)

private val VoliofunDarkColorScheme = darkColorScheme(
    primary = CyanAccent,
    onPrimary = Color(0xFF002429),
    primaryContainer = Color(0xFF003B45),
    onPrimaryContainer = CyanAccent,
    secondary = Color(0xFF38BDF8),
    onSecondary = Color(0xFF082F49),
    background = BgDark,
    onBackground = TextPrimary,
    surface = SurfaceDark,
    onSurface = TextPrimary,
    surfaceVariant = SurfaceVariantDark,
    onSurfaceVariant = TextSecondary,
    outline = BorderDark,
    error = EstopRed,
    onError = Color.White
)

@Composable
fun VoliofunTheme(content: @Composable () -> Unit) {
    MaterialTheme(
        colorScheme = VoliofunDarkColorScheme,
        content = content
    )
}
