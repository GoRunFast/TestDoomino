package com.languageaudioplayer.service

import android.app.Notification
import android.app.NotificationChannel
import android.app.NotificationManager
import android.app.PendingIntent
import android.content.Context
import android.content.Intent
import android.os.Build
import androidx.core.app.NotificationCompat
import com.languageaudioplayer.R
import com.languageaudioplayer.ui.MainActivity

/**
 * Service for audio playback with foreground notification
 */
class AudioPlaybackService {
    
    companion object {
        const val NOTIFICATION_CHANNEL_ID = "audio_playback_channel"
        const val NOTIFICATION_ID = 1001
        
        private var instance: AudioPlaybackService? = null
        
        fun getInstance(): AudioPlaybackService {
            if (instance == null) {
                instance = AudioPlaybackService()
            }
            return instance!!
        }
    }
    
    private var isForeground = false
    
    /**
     * Create notification channel for Android O and above
     */
    fun createNotificationChannel(context: Context) {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            val channel = NotificationChannel(
                NOTIFICATION_CHANNEL_ID,
                "Audio Playback",
                NotificationManager.IMPORTANCE_LOW
            ).apply {
                description = "Audio playback controls"
                setShowBadge(false)
            }
            
            val notificationManager = context.getSystemService(Context.NOTIFICATION_SERVICE) as NotificationManager
            notificationManager.createNotificationChannel(channel)
        }
    }
    
    /**
     * Create notification for foreground service
     */
    fun createNotification(context: Context, trackName: String, isPlaying: Boolean): Notification {
        val intent = Intent(context, MainActivity::class.java).apply {
            flags = Intent.FLAG_ACTIVITY_SINGLE_TOP
        }
        
        val pendingIntent = PendingIntent.getActivity(
            context,
            0,
            intent,
            PendingIntent.FLAG_UPDATE_CURRENT or PendingIntent.FLAG_IMMUTABLE
        )
        
        // Action buttons
        val playPauseIntent = Intent("com.languageaudioplayer.PLAY_PAUSE")
        val playPausePendingIntent = PendingIntent.getBroadcast(
            context,
            1,
            playPauseIntent,
            PendingIntent.FLAG_UPDATE_CURRENT or PendingIntent.FLAG_IMMUTABLE
        )
        
        val nextIntent = Intent("com.languageaudioplayer.NEXT")
        val nextPendingIntent = PendingIntent.getBroadcast(
            context,
            2,
            nextIntent,
            PendingIntent.FLAG_UPDATE_CURRENT or PendingIntent.FLAG_IMMUTABLE
        )
        
        val prevIntent = Intent("com.languageaudioplayer.PREV")
        val prevPendingIntent = PendingIntent.getBroadcast(
            context,
            3,
            prevIntent,
            PendingIntent.FLAG_UPDATE_CURRENT or PendingIntent.FLAG_IMMUTABLE
        )
        
        return NotificationCompat.Builder(context, NOTIFICATION_CHANNEL_ID)
            .setContentTitle(trackName)
            .setContentText("Language Audio Player")
            .setSmallIcon(R.drawable.ic_music_note)
            .setContentIntent(pendingIntent)
            .addAction(
                R.drawable.ic_skip_previous,
                "Previous",
                prevPendingIntent
            )
            .addAction(
                if (isPlaying) R.drawable.ic_pause else R.drawable.ic_play_arrow,
                if (isPlaying) "Pause" else "Play",
                playPausePendingIntent
            )
            .addAction(
                R.drawable.ic_skip_next,
                "Next",
                nextPendingIntent
            )
            .setStyle(androidx.media.app.NotificationCompat.MediaStyle())
            .build()
    }
    
    /**
     * Start foreground service
     */
    fun startForeground(context: Context, trackName: String, isPlaying: Boolean) {
        if (!isForeground) {
            createNotificationChannel(context)
            val notification = createNotification(context, trackName, isPlaying)
            
            // Note: In actual implementation, this would be called from a Service class
            // This is a simplified version for the example
            isForeground = true
        }
    }
    
    /**
     * Stop foreground service
     */
    fun stopForeground() {
        isForeground = false
    }
    
    /**
     * Update notification
     */
    fun updateNotification(context: Context, trackName: String, isPlaying: Boolean) {
        if (isForeground) {
            val notification = createNotification(context, trackName, isPlaying)
            val notificationManager = context.getSystemService(Context.NOTIFICATION_SERVICE) as NotificationManager
            notificationManager.notify(NOTIFICATION_ID, notification)
        }
    }
}
