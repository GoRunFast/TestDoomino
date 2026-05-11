package com.languageaudioplayer.ui

import androidx.lifecycle.ViewModel
import androidx.lifecycle.ViewModelProvider
import com.languageaudioplayer.model.AudioFile
import com.languageaudioplayer.model.PlaybackState
import com.languageaudioplayer.model.PlayerSettings
import com.languageaudioplayer.service.PlayerController
import kotlinx.coroutines.flow.StateFlow

/**
 * ViewModel for MainActivity
 */
class MainViewModel(private val playerController: PlayerController) : ViewModel() {
    
    val playerState: StateFlow<PlaybackState> = playerController.playerState
    val settings: StateFlow<PlayerSettings> = playerController.settings
    
    fun getCurrentFile(): AudioFile? {
        // Get current file from player controller
        // This is a simplified implementation
        return null
    }
    
    override fun onCleared() {
        super.onCleared()
        playerController.release()
    }
}

/**
 * ViewModel Factory for MainViewModel
 */
class MainViewModelFactory(private val playerController: PlayerController) : ViewModelProvider.Factory {
    
    @Suppress("UNCHECKED_CAST")
    override fun <T : ViewModel> create(modelClass: Class<T>): T {
        if (modelClass.isAssignableFrom(MainViewModel::class.java)) {
            return MainViewModel(playerController) as T
        }
        throw IllegalArgumentException("Unknown ViewModel class")
    }
}
