package com.languageaudioplayer.ui

import android.os.Bundle
import android.view.View
import androidx.appcompat.app.AppCompatActivity
import androidx.lifecycle.ViewModelProvider
import androidx.lifecycle.lifecycleScope
import com.languageaudioplayer.R
import com.languageaudioplayer.databinding.ActivityMainBinding
import com.languageaudioplayer.model.PlayerSettings
import com.languageaudioplayer.service.PlayerController
import kotlinx.coroutines.flow.collectLatest
import kotlinx.coroutines.launch

class MainActivity : AppCompatActivity() {
    
    private lateinit var binding: ActivityMainBinding
    private lateinit var viewModel: MainViewModel
    private lateinit var playerController: PlayerController
    
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        
        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)
        
        // Initialize player controller
        playerController = PlayerController(this)
        
        // Initialize ViewModel
        viewModel = ViewModelProvider(this, MainViewModelFactory(playerController))[MainViewModel::class.java]
        
        setupUI()
        observeState()
    }
    
    private fun setupUI() {
        // Main playback controls
        binding.btnPlayPause.setOnClickListener {
            playerController.togglePlayPause()
        }
        
        binding.btnPrevious.setOnClickListener {
            playerController.previous()
        }
        
        binding.btnNext.setOnClickListener {
            playerController.next()
        }
        
        binding.btnSkipBackward.setOnClickListener {
            playerController.skipBackward()
        }
        
        binding.btnSkipForward.setOnClickListener {
            playerController.skipForward()
        }
        
        // Additional controls
        binding.btnOpenFolder.setOnClickListener {
            openFolderPicker()
        }
        
        binding.btnSilenceThreshold.setOnClickListener {
            showSilenceThresholdDialog()
        }
        
        binding.btnRepeatCount.setOnClickListener {
            showRepeatCountDialog()
        }
        
        binding.btnPlaybackSpeed.setOnClickListener {
            showPlaybackSpeedDialog()
        }
        
        binding.btnLoopTrack.setOnClickListener {
            toggleLoopTrack()
        }
        
        binding.btnLoopFolder.setOnClickListener {
            toggleLoopFolder()
        }
        
        // Drawer layout
        binding.drawerToggle.setOnClickListener {
            binding.drawerLayout.open()
        }
    }
    
    private fun observeState() {
        lifecycleScope.launch {
            viewModel.playerState.collectLatest { state ->
                // Update play/pause button
                if (state.isPlaying) {
                    binding.btnPlayPause.setImageResource(R.drawable.ic_pause)
                } else {
                    binding.btnPlayPause.setImageResource(R.drawable.ic_play_arrow)
                }
                
                // Update track info
                val currentFile = viewModel.getCurrentFile()
                binding.tvTrackName.text = currentFile?.name ?: "No file selected"
                
                // Update progress
                updateProgress()
            }
        }
        
        lifecycleScope.launch {
            viewModel.settings.collectLatest { settings ->
                updateSettingsUI(settings)
            }
        }
    }
    
    private fun updateProgress() {
        val position = playerController.getCurrentPosition()
        val duration = playerController.getDuration()
        
        binding.progressSeekBar.max = duration.toInt()
        binding.progressSeekBar.progress = position.toInt()
        
        binding.tvCurrentTime.text = formatTime(position)
        binding.tvTotalTime.text = formatTime(duration)
    }
    
    private fun updateSettingsUI(settings: PlayerSettings) {
        binding.tvSilenceThreshold.text = "${settings.silenceThresholdMs} ms"
        binding.tvRepeatCount.text = "${settings.repeatCount}x"
        binding.tvPlaybackSpeed.text = "${settings.playbackSpeed}x"
        
        binding.btnLoopTrack.isSelected = settings.loopTrack
        binding.btnLoopFolder.isSelected = settings.loopFolder
    }
    
    private fun openFolderPicker() {
        // Use Storage Access Framework to pick a directory
        val intent = android.content.Intent(android.content.Intent.ACTION_OPEN_DOCUMENT_TREE)
        startActivityForResult(intent, REQUEST_PICK_FOLDER)
    }
    
    override fun onActivityResult(requestCode: Int, resultCode: Int, data: android.content.Intent?) {
        super.onActivityResult(requestCode, resultCode, data)
        
        if (requestCode == REQUEST_PICK_FOLDER && resultCode == RESULT_OK) {
            data?.data?.let { uri ->
                // Take persistable URI permission
                contentResolver.takePersistableUriPermission(
                    uri,
                    android.content.Intent.FLAG_GRANT_READ_URI_PERMISSION
                )
                
                // Load audio files from the directory
                playerController.loadDirectory(uri)
            }
        }
    }
    
    private fun showSilenceThresholdDialog() {
        val currentValue = playerController.settings.value.silenceThresholdMs
        
        val options = listOf(200L, 300L, 500L, 800L, 1000L, 1500L, 2000L)
        val currentIndex = options.indexOf(currentValue).coerceAtLeast(0)
        
        androidx.appcompat.app.AlertDialog.Builder(this)
            .setTitle("Silence Threshold")
            .setSingleChoiceItems(
                options.map { "$it ms" }.toTypedArray(),
                currentIndex
            ) { dialog, which ->
                playerController.setSilenceThreshold(options[which])
                dialog.dismiss()
            }
            .setNegativeButton("Cancel", null)
            .show()
    }
    
    private fun showRepeatCountDialog() {
        val currentValue = playerController.settings.value.repeatCount
        
        val options = listOf(1, 2, 3, 4, 5, 6, 8, 10)
        val currentIndex = options.indexOf(currentValue).coerceAtLeast(0)
        
        androidx.appcompat.app.AlertDialog.Builder(this)
            .setTitle("Repeat Count")
            .setSingleChoiceItems(
                options.map { it.toString() }.toTypedArray(),
                currentIndex
            ) { dialog, which ->
                playerController.setRepeatCount(options[which])
                dialog.dismiss()
            }
            .setNegativeButton("Cancel", null)
            .show()
    }
    
    private fun showPlaybackSpeedDialog() {
        val currentValue = playerController.settings.value.playbackSpeed
        
        val options = listOf(0.5f, 0.75f, 1.0f, 1.25f, 1.5f, 1.75f, 2.0f)
        val currentIndex = options.indexOf(currentValue).coerceAtLeast(0)
        
        androidx.appcompat.app.AlertDialog.Builder(this)
            .setTitle("Playback Speed")
            .setSingleChoiceItems(
                options.map { "${it}x" }.toTypedArray(),
                currentIndex
            ) { dialog, which ->
                playerController.setPlaybackSpeed(options[which])
                dialog.dismiss()
            }
            .setNegativeButton("Cancel", null)
            .show()
    }
    
    private fun toggleLoopTrack() {
        val current = playerController.settings.value.loopTrack
        playerController.setLoopTrack(!current)
    }
    
    private fun toggleLoopFolder() {
        val current = playerController.settings.value.loopFolder
        playerController.setLoopFolder(!current)
    }
    
    private fun formatTime(ms: Long): String {
        val seconds = ms / 1000
        val minutes = seconds / 60
        val secs = seconds % 60
        return String.format("%02d:%02d", minutes, secs)
    }
    
    override fun onDestroy() {
        super.onDestroy()
        playerController.release()
    }
    
    companion object {
        private const val REQUEST_PICK_FOLDER = 1001
    }
}
