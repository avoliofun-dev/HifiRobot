package com.voliofun.companion.navigation

import android.service.notification.StatusBarNotification
import com.voliofun.companion.companion.NavigationUiState

interface NavigationProvider {
    fun isNavigationPackage(packageName: String): Boolean
    fun extractNavigation(sbn: StatusBarNotification): NavigationUiState?
    fun onNavigationRemoved(packageName: String): NavigationUiState
}
