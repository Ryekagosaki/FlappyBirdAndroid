#pragma once

#include <SLES/OpenSLES.h>
#include <SLES/OpenSLES_Android.h>
#include <android/log.h>
#include <array>
#include <cstdint>
#include <vector>

enum class SoundId {
    Flap,
    Score,
    Hit
};

class AudioEngine {
public:
    void init();
    void shutdown();
    void pause();
    void resume();
    void play(SoundId sound);
    void setMusicEnabled(bool enabled);

private:
    static constexpr int kSoundCount = 3;

    bool initialized_ = false;
    bool musicEnabled_ = true;
    SLObjectItf engineObject_ = nullptr;
    SLEngineItf engineEngine_ = nullptr;
    SLObjectItf outputMixObject_ = nullptr;
    std::array<SLObjectItf, kSoundCount> playerObjects_{};
    std::array<SLPlayItf, kSoundCount> players_{};
    std::array<SLAndroidSimpleBufferQueueItf, kSoundCount> queues_{};
    std::array<std::vector<int16_t>, kSoundCount> buffers_{};

    bool createEngine();
    bool createPlayer(int index);
    void destroyPlayers();
    void buildBuffers();
};
