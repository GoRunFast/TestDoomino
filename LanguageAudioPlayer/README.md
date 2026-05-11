# Language Audio Player

An Android application for learning foreign languages through audio playback with segment repetition.

## Features

### Core Functionality
1. **Folder Selection**: Users can select a folder containing audio files
2. **Silence-based Segmentation**: Audio files are automatically split into segments based on silence detection
3. **Segment Repetition**: Each segment is repeated N times (configurable) before moving to the next
4. **Sequential Playback**: Plays through all segments of a file, then optionally moves to the next file

### Configurable Settings (via side panel)
- **Silence Threshold**: Minimum silence duration (in milliseconds) to be considered a segment separator
- **Repeat Count**: Number of times each segment should be repeated
- **Skip Duration**: How many seconds to skip forward/backward within a track
- **Playback Speed**: Adjust playback speed (0.5x to 2.0x)
- **Loop Track**: Repeat the current track indefinitely
- **Loop Folder**: Repeat all tracks in the folder

### User Interface Controls

#### Main Controls
- Skip backward (configurable seconds)
- Previous segment/track
- Play/Pause
- Next segment/track
- Skip forward (configurable seconds)

#### Additional Controls
- Open folder
- Set silence threshold
- Set repeat count
- Set playback speed
- Toggle loop track
- Toggle loop folder

## How It Works

1. User selects a folder containing audio files using the Storage Access Framework
2. The app scans the folder for audio files and analyzes each one
3. Audio files are split into segments based on detected silence periods
4. During playback:
   - Each segment plays N times (where N is the configured repeat count)
   - After all repeats, the next segment plays
   - At the end of a file, behavior depends on loop settings

### Special Case: Repeat Count = 1
When repeat count is set to 1, the app behaves like a regular audio player, playing through the file normally without repeating segments.

## Project Structure

```
LanguageAudioPlayer/
├── app/
│   ├── src/main/
│   │   ├── java/com/languageaudioplayer/
│   │   │   ├── model/          # Data models
│   │   │   │   └── Models.kt
│   │   │   ├── service/        # Player controller and services
│   │   │   │   ├── AudioPlaybackService.kt
│   │   │   │   └── PlayerController.kt
│   │   │   ├── ui/             # Activities and ViewModels
│   │   │   │   ├── MainActivity.kt
│   │   │   │   └── MainViewModel.kt
│   │   │   └── util/           # Utility classes
│   │   │       ├── AudioProcessor.kt
│   │   │       └── PreferencesHelper.kt
│   │   ├── res/
│   │   │   ├── layout/         # UI layouts
│   │   │   ├── drawable/       # Vector icons
│   │   │   ├── menu/           # Navigation menu
│   │   │   └── values/         # Strings, colors, themes
│   │   └── AndroidManifest.xml
│   └── build.gradle
├── build.gradle
├── settings.gradle
└── gradle.properties
```

## Technical Requirements

- Minimum SDK: 24 (Android 7.0)
- Target SDK: 34 (Android 14)
- Kotlin 1.9.0
- AndroidX libraries
- Material Design Components

## Permissions

- `READ_EXTERNAL_STORAGE` (for Android 12 and below)
- `READ_MEDIA_AUDIO` (for Android 13+)
- `FOREGROUND_SERVICE` (for background playback)
- `FOREGROUND_SERVICE_MEDIA_PLAYBACK`

## Building

1. Open the project in Android Studio
2. Sync Gradle files
3. Build and run on an emulator or physical device

## Usage

1. Launch the app
2. Tap "Open Folder" or use the navigation drawer
3. Select a folder containing audio files
4. Adjust settings as needed (silence threshold, repeat count, etc.)
5. Press play to start listening
6. Use the controls to navigate between segments and tracks

## License

This project is provided as-is for educational purposes.
