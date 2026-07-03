# Flappy Bird C++ - Advanced Edition Build Guide

## Prerequisites
- Android Studio Arctic Fox or newer
- Android NDK 27.0.12077973
- CMake 3.22.1
- JDK 17

## Building the APK

### Step 1: Setup Environment
```bash
# Set environment variables
export ANDROID_SDK_ROOT=/path/to/android/sdk
export ANDROID_NDK_ROOT=/path/to/android/ndk
```

### Step 2: Build with Gradle
```bash
cd FlappyCppAndroid
./gradlew assembleDebug
```

### Step 3: Build Release APK
```bash
./gradlew assembleRelease
```

### Step 4: Install via ADB
```bash
adb install -r app/build/outputs/apk/debug/app-debug.apk
```

### Step 5: Run
```bash
adb shell am start -n com.example.flappycpp/.MainActivity
```

## Project Structure

```
FlappyCppAndroid/
├── app/
│   └── src/
│       └── main/
│           ├── cpp/
│           │   ├── core/
│           │   │   ├── ECS.h/cpp          - Entity Component System
│           │   │   ├── TextureAtlas.h/cpp   - Sprite rendering & atlas
│           │   │   ├── ParticleSystem.h/cpp - Particle effects
│           │   │   ├── RankingSystem.h/cpp  - 7-tier ranking system
│           │   │   ├── StorageManager.h/cpp - Persistent save data
│           │   │   ├── ShopSystem.h/cpp     - Shop & purchases
│           │   │   ├── BadgeRenderer.h/cpp  - Rank badge rendering
│           │   │   ├── UIComponents.h/cpp   - UI system
│           │   │   ├── Easing.h           - Tween animations
│           │   │   ├── Game.h/cpp         - Main game logic
│           │   │   ├── Renderer.h/cpp     - OpenGL renderer
│           │   │   ├── AudioEngine.h/cpp    - Sound effects
│           │   │   └── MathTypes.h        - Math utilities
│           │   ├── native_bridge.cpp      - JNI bridge
│           │   └── CMakeLists.txt
│           └── java/
│               └── com/example/flappycpp/
│                   ├── MainActivity.java
│                   └── NativeRenderer.java
```

## Features Implemented

### 1. ECS Architecture
- Entity manager with object pooling
- Components: Transform, Sprite, Animation, Physics, Lifetime, Particle, Tween

### 2. Texture Atlas & Rendering
- SpriteBatch for efficient rendering
- Anti-aliasing support (GL_LINEAR filtering)
- Frame-by-frame animation support

### 3. Ranked Mode (7 Tiers)
- Warrior (0-100) - Bronze/Eagle badge
- Elite (100-200) - Silver/Ram badge
- Master (200-400) - Gold/Lion badge
- Grandmaster (400-600) - Silver/Wolf badge with blue accents
- Legend (600-1200) - Red-Gold Lion with gem
- Mythical (1200-5000) - Purple Dragon with crystal
- Godless (5000-120000) - Divine Golden with glow/aura

### 4. Particle System
- Dust effect on ground collision
- Feather emission on game over
- Coin glow particle effect

### 5. Persistent Storage
- JSON-based save system
- Tracks: coins, highest rank, total score, games played, play time

### 6. Shop System
- 16 bird skins (including premium)
- Trail effects
- Background themes

### 7. Season System
- Monthly reset
- Season rewards by rank
- Exclusive rewards for high ranks

## Google Play Billing Integration

Add to `build.gradle`:
```gradle
dependencies {
    implementation 'com.android.billingclient:billing:6.0.1'
}
```

Native methods to implement:
```cpp
// In native_bridge.cpp
extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_ShopActivity_nativePurchaseCoins(JNIEnv*, jobject, jint coins) {
    // Handle coin purchase
    // storage_.addCoins(coins);
    // storage_.save();
}
```

## Android Lifecycle Handling

The game properly handles:
- `onPause()` - Pauses audio and game state
- `onResume()` - Resumes audio and updates frame timer
- Save data persistence on game over

## Testing on Device

```bash
# Build and install
./gradlew assembleDebug && adb install -r app/build/outputs/apk/debug/app-debug.apk

# View logs
adb logcat | grep FlappyCpp

# Clear app data for fresh start
adb shell pm clear com.example.flappycpp
```

## Performance Optimizations

1. Object pooling for entities and particles
2. Efficient sprite batching
3. Reduced draw calls via vertex buffer batching
4. Texture atlas for sprite packing