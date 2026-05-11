package com.languageaudioplayer.model

/**
 * Represents a segment of an audio file split by silence detection
 */
data class AudioSegment(
    val startTimeMs: Long,
    val endTimeMs: Long,
    val durationMs: Long
) {
    fun getDurationSeconds(): Float = durationMs / 1000f
}

/**
 * Represents an audio file with its segments
 */
data class AudioFile(
    val uri: String,
    val name: String,
    val path: String,
    val durationMs: Long,
    val segments: List<AudioSegment> = emptyList()
)

/**
 * Playback state for the audio player
 */
data class PlaybackState(
    val isPlaying: Boolean = false,
    val currentFileIndex: Int = 0,
    val currentSegmentIndex: Int = 0,
    val currentRepeatIndex: Int = 0,
    val currentPositionMs: Long = 0,
    val playbackSpeed: Float = 1.0f
)

/**
 * Settings for the audio player
 */
data class PlayerSettings(
    val silenceThresholdMs: Long = 500L,
    val repeatCount: Int = 3,
    val skipSeconds: Int = 10,
    val playbackSpeed: Float = 1.0f,
    val loopTrack: Boolean = false,
    val loopFolder: Boolean = true
)
