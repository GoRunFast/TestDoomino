package com.languageaudioplayer.util

import android.content.Context
import android.content.SharedPreferences
import androidx.preference.PreferenceManager
import com.languageaudioplayer.model.PlayerSettings

/**
 * Helper class for managing app preferences
 */
class PreferencesHelper(context: Context) {
    
    private val prefs: SharedPreferences = PreferenceManager.getDefaultSharedPreferences(context)
    
    companion object {
        private const val KEY_SILENCE_THRESHOLD = "silence_threshold"
        private const val KEY_REPEAT_COUNT = "repeat_count"
        private const val KEY_SKIP_SECONDS = "skip_seconds"
        private const val KEY_PLAYBACK_SPEED = "playback_speed"
        private const val KEY_LOOP_TRACK = "loop_track"
        private const val KEY_LOOP_FOLDER = "loop_folder"
        
        // Default values
        const val DEFAULT_SILENCE_THRESHOLD_MS = 500L
        const val DEFAULT_REPEAT_COUNT = 3
        const val DEFAULT_SKIP_SECONDS = 10
        const val DEFAULT_PLAYBACK_SPEED = 1.0f
        const val DEFAULT_LOOP_TRACK = false
        const val DEFAULT_LOOP_FOLDER = true
    }
    
    var silenceThresholdMs: Long
        get() = prefs.getLong(KEY_SILENCE_THRESHOLD, DEFAULT_SILENCE_THRESHOLD_MS)
        set(value) = prefs.edit().putLong(KEY_SILENCE_THRESHOLD, value).apply()
    
    var repeatCount: Int
        get() = prefs.getInt(KEY_REPEAT_COUNT, DEFAULT_REPEAT_COUNT)
        set(value) = prefs.edit().putInt(KEY_REPEAT_COUNT, value).apply()
    
    var skipSeconds: Int
        get() = prefs.getInt(KEY_SKIP_SECONDS, DEFAULT_SKIP_SECONDS)
        set(value) = prefs.edit().putInt(KEY_SKIP_SECONDS, value).apply()
    
    var playbackSpeed: Float
        get() = prefs.getFloat(KEY_PLAYBACK_SPEED, DEFAULT_PLAYBACK_SPEED)
        set(value) = prefs.edit().putFloat(KEY_PLAYBACK_SPEED, value).apply()
    
    var loopTrack: Boolean
        get() = prefs.getBoolean(KEY_LOOP_TRACK, DEFAULT_LOOP_TRACK)
        set(value) = prefs.edit().putBoolean(KEY_LOOP_TRACK, value).apply()
    
    var loopFolder: Boolean
        get() = prefs.getBoolean(KEY_LOOP_FOLDER, DEFAULT_LOOP_FOLDER)
        set(value) = prefs.edit().putBoolean(KEY_LOOP_FOLDER, value).apply()
    
    fun getPlayerSettings(): PlayerSettings {
        return PlayerSettings(
            silenceThresholdMs = silenceThresholdMs,
            repeatCount = repeatCount,
            skipSeconds = skipSeconds,
            playbackSpeed = playbackSpeed,
            loopTrack = loopTrack,
            loopFolder = loopFolder
        )
    }
    
    fun savePlayerSettings(settings: PlayerSettings) {
        silenceThresholdMs = settings.silenceThresholdMs
        repeatCount = settings.repeatCount
        skipSeconds = settings.skipSeconds
        playbackSpeed = settings.playbackSpeed
        loopTrack = settings.loopTrack
        loopFolder = settings.loopFolder
    }
}
