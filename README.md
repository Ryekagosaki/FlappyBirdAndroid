# Text Editor Pro - Mobile Code Editor with Alpine Linux Terminal

A powerful mobile text editor application for Android with integrated Alpine Linux terminal emulator and in-app APK build capabilities.

## Features

### 1. Text Editor
- Syntax highlighting support (basic)
- Monospace font for code editing
- Line counter and file status tracking
- File open/save functionality
- Support for external storage access
- Recent files tracking

### 2. Alpine Linux Terminal Emulator
- Full terminal interface with command history
- Built-in commands:
  - `help` - Show available commands
  - `ls` - List directory contents
  - `cd` - Change directory
  - `pwd` - Print working directory
  - `cat` - Display file contents
  - `echo` - Print text
  - `mkdir` - Create directories
  - `rm` - Remove files/directories
  - `whoami` - Show current user
  - `uname` - System information
  - `date` - Show date/time
  - `history` - Command history
  - `clear` - Clear terminal screen

### 3. In-App APK Build System
- Build Android APKs directly from the app
- Gradle build integration
- Support for:
  - Java/Kotlin compilation
  - Resource processing
  - APK packaging and signing
- Build output display in terminal

### 4. User Interface
- Dark theme optimized for coding
- Toolbar with quick actions
- Status bar showing file info and line count
- Toggle between editor and terminal views
- Material Design principles

## Architecture

```
app/src/main/java/com/texteditor/mobile/
├── MainActivity.java      - Main activity and UI management
├── TerminalView.java      - Terminal emulator UI component
└── TerminalManager.java   - Terminal command execution logic
```

## Building the APK

### Prerequisites
- Android Studio or command-line build tools
- JDK 17 or higher
- Android SDK with API level 35
- NDK version 27.0.12077973 (optional, not used in this version)

### Build Commands

```bash
# Navigate to project directory
cd /workspace

# Build debug APK
./gradlew assembleDebug

# Install on connected device
adb install -r app/build/outputs/apk/debug/app-debug.apk

# Build release APK (requires signing configuration)
./gradlew assembleRelease
```

### In-App Building

Once the app is installed, you can build APKs from within the terminal:

```
$ build apk
$ gradle assembleDebug
```

## Permissions

The app requires the following permissions:
- `READ_EXTERNAL_STORAGE` - Read files from storage
- `WRITE_EXTERNAL_STORAGE` - Save files to storage
- `MANAGE_EXTERNAL_STORAGE` - Access all files (Android 11+)
- `INTERNET` - Network access for package downloads

## Usage Guide

### Editing Files
1. Open the app
2. Use the menu button (☰) to create new file or open existing
3. Edit code in the editor panel
4. Save using the menu or terminal commands

### Using Terminal
1. Tap the terminal button (⌨) in the toolbar
2. Enter commands in the input field
3. Use arrow keys to navigate command history
4. Type `help` for available commands

### Building Projects
1. Open or create a project in the editor
2. Switch to terminal view
3. Run build commands:
   ```
   $ build apk
   ```
4. Check build output in terminal
5. Find APK at: `/workspace/app/build/outputs/apk/debug/app-debug.apk`

## Technical Details

- **Minimum SDK**: 23 (Android 6.0)
- **Target SDK**: 35 (Android 15)
- **Language**: Java
- **Theme**: Material Dark
- **Package Name**: com.texteditor.mobile

## Future Enhancements

- Real Alpine Linux chroot environment
- Package manager (apk) integration
- Git version control support
- Advanced syntax highlighting
- Multiple file tabs
- Code completion
- SSH client integration
- Plugin system

## License

This project is provided as-is for educational purposes.
