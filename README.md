# Flappy Bird C++ - Advanced Edition

## Features Implemented

### 1. ECS Architecture (`ECS.h`)
- Entity manager with object pooling
- Components: Transform, Sprite, Animation, Physics, Lifetime, Particle, Tween, PlayerStats
- Efficient entity creation/destruction with reuse

### 2. Texture Atlas & Sprite Rendering (`TextureAtlas.h/cpp`, `SpriteBatch`)
- Texture atlas management
- Sprite batching with anti-aliasing (GL_LINEAR filtering)
- UV coordinate support for sprite frames
- Rotated sprite rendering

### 3. Particle System (`ParticleSystem.h/cpp`)
- Dust effect on ground collision
- Feather emission on game over
- Coin glow particles for coin collection
- Object pooling for 500 particles max

### 4. Ranking System (`RankingSystem.h/cpp`)
- 7 Tier Ranking:
  - **Warrior** (0-100): Bronze/Eagle badge
  - **Elite** (100-200): Silver/Ram badge
  - **Master** (200-400): Gold/Lion badge
  - **Grandmaster** (400-600): Silver/Wolf with blue accents
  - **Legend** (600-1200): Red-Gold Lion with gem
  - **Mythical** (1200-5000): Purple Dragon with crystal
  - **Godless** (5000-120000): Divine Golden with glow/aura

### 5. Storage Manager (`StorageManager.h/cpp`)
- JSON-based persistent storage
- Tracks: coins, highest rank, highest score, total score, games played, play time
- Daily login streak system
- Daily mission tracking (pipes, coins, games)

### 6. Shop System (`ShopSystem.h/cpp`)
- 16 bird skins (including premium variants)
- Trail effects (Diamond, Fire, Ice)
- Background themes (Sunset, Night, Rainbow)
- Purchase/unlock system

### 7. Easing Functions (`Easing.h`)
- 21 easing types: Linear, Quadratic, Cubic, Quartic, Quintic, Sine, Elastic, Bounce
- Tween class for smooth animations
- TweenManager for managing multiple tweens

### 8. Badge Renderer (`BadgeRenderer.h/cpp`)
- Shield shape rendering
- Decorative elements (gems, stars) per rank
- Progress bar for rank advancement
- Leaderboard podium rendering

### 9. Season System (`RankingSystem.h/cpp`)
- Monthly season reset (automatic)
- Season rewards based on highest rank achieved
- Exclusive rewards for high ranks

## Scoring System
- Each pipe passed = 5 points
- Consecutive pipes multiply score potential
- Coins randomly appear in pipe gaps (20% chance)
- Coin collection = 10 points

## Building

```bash
cd FlappyCppAndroid
./gradlew assembleDebug
adb install -r app/build/outputs/apk/debug/app-debug.apk
```

## Architecture

```
core/
├── ECS.h          - Entity Component System
├── TextureAtlas.h - Texture and sprite batching
├── ParticleSystem.h - Particle effects
├── RankingSystem.h - 7-tier ranking
├── StorageManager.h - Persistent save data
├── ShopSystem.h   - Shop and purchases
├── Easing.h       - Tween animations
├── BadgeRenderer.h - Rank badge visuals
├── Game.h         - Main game logic
├── Renderer.h     - OpenGL renderer
├── AudioEngine.h  - Sound effects
└── MathTypes.h    - Math utilities
```