package com.languageaudioplayer.service

import android.content.Context
import android.media.MediaPlayer
import android.net.Uri
import android.os.Handler
import android.os.Looper
import com.languageaudioplayer.model.AudioFile
import com.languageaudioplayer.model.AudioSegment
import com.languageaudioplayer.model.PlaybackState
import com.languageaudioplayer.model.PlayerSettings
import com.languageaudioplayer.util.PreferencesHelper
import kotlinx.coroutines.*
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow

/**
 * Main player controller that manages audio playback with segment repetition
 */
class PlayerController(private val context: Context) {
    
    private val mediaPlayer = MediaPlayer()
    private val preferencesHelper = PreferencesHelper(context)
    private val handler = Handler(Looper.getMainLooper())
    
    private val _playerState = MutableStateFlow(PlaybackState())
    val playerState: StateFlow<PlaybackState> = _playerState.asStateFlow()
    
    private val _settings = MutableStateFlow(preferencesHelper.getPlayerSettings())
    val settings: StateFlow<PlayerSettings> = _settings.asStateFlow()
    
    private var audioFiles: List<AudioFile> = emptyList()
    private var processedFiles: Map<String, AudioFile> = emptyMap()
    
    private var playbackJob: Job? = null
    
    init {
        setupMediaPlayerListeners()
    }
    
    private fun setupMediaPlayerListeners() {
        mediaPlayer.setOnCompletionListener {
            onSegmentComplete()
        }
        
        mediaPlayer.setOnErrorListener { mp, what, extra ->
            handleError(what, extra)
            true
        }
    }
    
    /**
     * Load audio files from a directory
     */
    fun loadDirectory(directoryUri: Uri) {
        stopPlayback()
        
        val files = com.languageaudioplayer.util.AudioProcessor.scanDirectory(context, directoryUri)
        audioFiles = files
        
        // Process files to create segments
        processAllFiles()
        
        if (audioFiles.isNotEmpty()) {
            _playerState.value = _playerState.value.copy(
                currentFileIndex = 0,
                currentSegmentIndex = 0,
                currentRepeatIndex = 0,
                currentPositionMs = 0
            )
        }
    }
    
    /**
     * Process all loaded files to create segments
     */
    private fun processAllFiles() {
        val processed = mutableMapOf<String, AudioFile>()
        val settings = _settings.value
        
        audioFiles.forEach { file ->
            val processedFile = com.languageaudioplayer.util.AudioProcessor.processAudioFile(
                context,
                file,
                settings.silenceThresholdMs
            )
            processed[file.uri] = processedFile
        }
        
        processedFiles = processed
    }
    
    /**
     * Start or resume playback
     */
    fun play() {
        if (audioFiles.isEmpty()) return
        
        if (_playerState.value.isPlaying) {
            pause()
            return
        }
        
        val currentState = _playerState.value
        val currentFile = getCurrentFile() ?: return
        
        try {
            if (!mediaPlayer.isPlaying) {
                val segment = getCurrentSegment()
                if (segment != null) {
                    seekToSegment(segment)
                }
                mediaPlayer.start()
                mediaPlayer.playbackParams = mediaPlayer.playbackParams.setSpeed(_settings.value.playbackSpeed)
                
                _playerState.value = currentState.copy(isPlaying = true)
                updateNotification()
            }
        } catch (e: Exception) {
            e.printStackTrace()
        }
    }
    
    /**
     * Pause playback
     */
    fun pause() {
        if (mediaPlayer.isPlaying) {
            mediaPlayer.pause()
            _playerState.value = _playerState.value.copy(isPlaying = false)
            updateNotification()
        }
    }
    
    /**
     * Toggle play/pause
     */
    fun togglePlayPause() {
        if (_playerState.value.isPlaying) {
            pause()
        } else {
            play()
        }
    }
    
    /**
     * Handle segment completion - repeat or move to next segment
     */
    private fun onSegmentComplete() {
        val currentState = _playerState.value
        val settings = _settings.value
        
        val currentFile = getCurrentFile() ?: return
        val segments = currentFile.segments
        
        if (segments.isEmpty()) {
            // No segments, treat as regular file
            handleFileComplete()
            return
        }
        
        val currentSegmentIndex = currentState.currentSegmentIndex
        val currentRepeatIndex = currentState.currentRepeatIndex
        
        // Check if we need to repeat this segment
        if (currentRepeatIndex < settings.repeatCount - 1) {
            // Repeat the same segment
            val newRepeatIndex = currentRepeatIndex + 1
            val segment = segments[currentSegmentIndex]
            
            _playerState.value = currentState.copy(currentRepeatIndex = newRepeatIndex)
            seekToSegment(segment)
            mediaPlayer.start()
        } else {
            // Move to next segment or next file
            if (currentSegmentIndex < segments.size - 1) {
                // Next segment in current file
                val newSegmentIndex = currentSegmentIndex + 1
                val newSegment = segments[newSegmentIndex]
                
                _playerState.value = currentState.copy(
                    currentSegmentIndex = newSegmentIndex,
                    currentRepeatIndex = 0
                )
                seekToSegment(newSegment)
                mediaPlayer.start()
            } else {
                // End of file
                handleFileComplete()
            }
        }
    }
    
    /**
     * Handle completion of a file
     */
    private fun handleFileComplete() {
        val currentState = _playerState.value
        val settings = _settings.value
        
        if (settings.loopTrack) {
            // Loop current track
            _playerState.value = currentState.copy(
                currentSegmentIndex = 0,
                currentRepeatIndex = 0
            )
            playCurrentFile()
        } else if (currentState.currentFileIndex < audioFiles.size - 1) {
            // Next file
            val newFileIndex = currentState.currentFileIndex + 1
            _playerState.value = currentState.copy(
                currentFileIndex = newFileIndex,
                currentSegmentIndex = 0,
                currentRepeatIndex = 0
            )
            playCurrentFile()
        } else if (settings.loopFolder) {
            // Loop folder - start from first file
            _playerState.value = currentState.copy(
                currentFileIndex = 0,
                currentSegmentIndex = 0,
                currentRepeatIndex = 0
            )
            playCurrentFile()
        } else {
            // Stop playback
            pause()
            _playerState.value = currentState.copy(
                currentSegmentIndex = 0,
                currentRepeatIndex = 0
            )
        }
    }
    
    /**
     * Play current file from current segment
     */
    private fun playCurrentFile() {
        val currentFile = getCurrentFile() ?: return
        
        try {
            mediaPlayer.reset()
            mediaPlayer.setDataSource(context, Uri.parse(currentFile.uri))
            mediaPlayer.prepare()
            
            val segment = getCurrentSegment()
            if (segment != null) {
                seekToSegment(segment)
            }
            
            mediaPlayer.start()
            mediaPlayer.playbackParams = mediaPlayer.playbackParams.setSpeed(_settings.value.playbackSpeed)
            
            _playerState.value = _playerState.value.copy(isPlaying = true)
            updateNotification()
        } catch (e: Exception) {
            e.printStackTrace()
        }
    }
    
    /**
     * Seek to a specific segment
     */
    private fun seekToSegment(segment: AudioSegment) {
        mediaPlayer.seekTo(segment.startTimeMs.toInt())
        _playerState.value = _playerState.value.copy(currentPositionMs = segment.startTimeMs)
    }
    
    /**
     * Get current file
     */
    private fun getCurrentFile(): AudioFile? {
        val currentIndex = _playerState.value.currentFileIndex
        if (currentIndex >= audioFiles.size) return null
        
        val file = audioFiles[currentIndex]
        return processedFiles[file.uri] ?: file
    }
    
    /**
     * Get current segment
     */
    private fun getCurrentSegment(): AudioSegment? {
        val currentFile = getCurrentFile() ?: return null
        val segmentIndex = _playerState.value.currentSegmentIndex
        
        if (currentFile.segments.isEmpty()) {
            // Return full file as one segment
            return AudioSegment(0, currentFile.durationMs, currentFile.durationMs)
        }
        
        if (segmentIndex >= currentFile.segments.size) return null
        
        return currentFile.segments[segmentIndex]
    }
    
    /**
     * Skip to next segment or file
     */
    fun next() {
        val currentState = _playerState.value
        val currentFile = getCurrentFile() ?: return
        
        if (currentFile.segments.isEmpty()) {
            // No segments, skip to next file
            handleFileComplete()
            return
        }
        
        val currentSegmentIndex = currentState.currentSegmentIndex
        
        if (currentSegmentIndex < currentFile.segments.size - 1) {
            // Next segment
            val newSegmentIndex = currentSegmentIndex + 1
            val newSegment = currentFile.segments[newSegmentIndex]
            
            _playerState.value = currentState.copy(
                currentSegmentIndex = newSegmentIndex,
                currentRepeatIndex = 0
            )
            seekToSegment(newSegment)
            if (currentState.isPlaying) {
                mediaPlayer.start()
            }
        } else {
            // Next file
            handleFileComplete()
        }
    }
    
    /**
     * Skip to previous segment or file
     */
    fun previous() {
        val currentState = _playerState.value
        val currentFile = getCurrentFile() ?: return
        
        if (currentFile.segments.isEmpty()) {
            // No segments, go to previous file
            if (currentState.currentFileIndex > 0) {
                _playerState.value = currentState.copy(
                    currentFileIndex = currentState.currentFileIndex - 1,
                    currentSegmentIndex = 0,
                    currentRepeatIndex = 0
                )
                playCurrentFile()
            }
            return
        }
        
        val currentSegmentIndex = currentState.currentSegmentIndex
        
        if (currentSegmentIndex > 0) {
            // Previous segment
            val newSegmentIndex = currentSegmentIndex - 1
            val newSegment = currentFile.segments[newSegmentIndex]
            
            _playerState.value = currentState.copy(
                currentSegmentIndex = newSegmentIndex,
                currentRepeatIndex = 0
            )
            seekToSegment(newSegment)
            if (currentState.isPlaying) {
                mediaPlayer.start()
            }
        } else {
            // Previous file
            if (currentState.currentFileIndex > 0) {
                _playerState.value = currentState.copy(
                    currentFileIndex = currentState.currentFileIndex - 1,
                    currentSegmentIndex = 0,
                    currentRepeatIndex = 0
                )
                playCurrentFile()
            } else {
                // Restart current file
                _playerState.value = currentState.copy(
                    currentSegmentIndex = 0,
                    currentRepeatIndex = 0
                )
                playCurrentFile()
            }
        }
    }
    
    /**
     * Skip forward by configured seconds
     */
    fun skipForward() {
        val skipMs = (_settings.value.skipSeconds * 1000).toLong()
        val newPosition = (mediaPlayer.currentPosition + skipMs).coerceAtMost(mediaPlayer.duration.toLong())
        mediaPlayer.seekTo(newPosition.toInt())
        _playerState.value = _playerState.value.copy(currentPositionMs = newPosition)
    }
    
    /**
     * Skip backward by configured seconds
     */
    fun skipBackward() {
        val skipMs = (_settings.value.skipSeconds * 1000).toLong()
        val newPosition = (mediaPlayer.currentPosition - skipMs).coerceAtLeast(0L)
        mediaPlayer.seekTo(newPosition.toInt())
        _playerState.value = _playerState.value.copy(currentPositionMs = newPosition)
    }
    
    /**
     * Update settings
     */
    fun updateSettings(settings: PlayerSettings) {
        preferencesHelper.savePlayerSettings(settings)
        _settings.value = settings
        
        // Apply playback speed immediately
        if (mediaPlayer.isPlaying) {
            mediaPlayer.playbackParams = mediaPlayer.playbackParams.setSpeed(settings.playbackSpeed)
        }
    }
    
    /**
     * Set playback speed
     */
    fun setPlaybackSpeed(speed: Float) {
        val newSettings = _settings.value.copy(playbackSpeed = speed)
        updateSettings(newSettings)
    }
    
    /**
     * Set silence threshold
     */
    fun setSilenceThreshold(thresholdMs: Long) {
        val newSettings = _settings.value.copy(silenceThresholdMs = thresholdMs)
        updateSettings(newSettings)
        
        // Re-process files with new threshold
        processAllFiles()
    }
    
    /**
     * Set repeat count
     */
    fun setRepeatCount(count: Int) {
        val newSettings = _settings.value.copy(repeatCount = count)
        updateSettings(newSettings)
    }
    
    /**
     * Set loop track
     */
    fun setLoopTrack(loop: Boolean) {
        val newSettings = _settings.value.copy(loopTrack = loop)
        updateSettings(newSettings)
    }
    
    /**
     * Set loop folder
     */
    fun setLoopFolder(loop: Boolean) {
        val newSettings = _settings.value.copy(loopFolder = loop)
        updateSettings(newSettings)
    }
    
    /**
     * Get current position in milliseconds
     */
    fun getCurrentPosition(): Long {
        return mediaPlayer.currentPosition.toLong()
    }
    
    /**
     * Get duration in milliseconds
     */
    fun getDuration(): Long {
        return mediaPlayer.duration.toLong()
    }
    
    /**
     * Handle media player errors
     */
    private fun handleError(what: Int, extra: Int) {
        _playerState.value = _playerState.value.copy(isPlaying = false)
        // Log error or show message to user
    }
    
    /**
     * Update notification
     */
    private fun updateNotification() {
        val currentFile = getCurrentFile() ?: return
        val audioService = AudioPlaybackService.getInstance()
        audioService.updateNotification(context, currentFile.name, _playerState.value.isPlaying)
    }
    
    /**
     * Stop and release player
     */
    fun stopPlayback() {
        pause()
        mediaPlayer.reset()
        playbackJob?.cancel()
    }
    
    /**
     * Release resources
     */
    fun release() {
        stopPlayback()
        mediaPlayer.release()
    }
}
