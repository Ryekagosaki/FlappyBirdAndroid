#include "AudioEngine.h"

#include <cmath>

namespace {
constexpr float kPi = 3.14159265359f;
constexpr int kAudioSampleRate = 44100;

int soundIndex(SoundId sound) {
    switch (sound) {
        case SoundId::Flap: return 0;
        case SoundId::Score: return 1;
        case SoundId::Hit: return 2;
    }
    return 0;
}

std::vector<int16_t> makeTone(float frequency, float seconds, float volume, bool descending) {
    const int count = static_cast<int>(kAudioSampleRate * seconds);
    std::vector<int16_t> data(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(kAudioSampleRate);
        const float env = 1.0f - static_cast<float>(i) / static_cast<float>(count);
        const float f = descending ? frequency * (1.0f - 0.55f * t / seconds) : frequency;
        const float sample = std::sin(2.0f * kPi * f * t) * volume * env;
        data[static_cast<size_t>(i)] = static_cast<int16_t>(sample * 32767.0f);
    }
    return data;
}
}

void AudioEngine::init() {
    if (initialized_) {
        return;
    }

    buildBuffers();
    if (!createEngine()) {
        __android_log_print(ANDROID_LOG_WARN, "FlappyCpp", "OpenSL ES init failed");
        return;
    }

    bool ok = true;
    for (int i = 0; i < kSoundCount; ++i) {
        ok = createPlayer(i) && ok;
    }
    initialized_ = ok;
    __android_log_print(ANDROID_LOG_INFO, "FlappyCpp", "AudioEngine initialized: %d", initialized_ ? 1 : 0);
}

void AudioEngine::shutdown() {
    destroyPlayers();
    if (outputMixObject_ != nullptr) {
        (*outputMixObject_)->Destroy(outputMixObject_);
        outputMixObject_ = nullptr;
    }
    if (engineObject_ != nullptr) {
        (*engineObject_)->Destroy(engineObject_);
        engineObject_ = nullptr;
        engineEngine_ = nullptr;
    }
    initialized_ = false;
}

void AudioEngine::pause() {
    if (initialized_) {
        __android_log_print(ANDROID_LOG_INFO, "FlappyCpp", "Audio paused");
    }
}

void AudioEngine::resume() {
    if (initialized_ && musicEnabled_) {
        __android_log_print(ANDROID_LOG_INFO, "FlappyCpp", "Audio resumed");
    }
}

void AudioEngine::play(SoundId sound) {
    if (!initialized_) {
        return;
    }

    const int index = soundIndex(sound);
    if (players_[index] == nullptr || queues_[index] == nullptr || buffers_[index].empty()) {
        return;
    }

    (*players_[index])->SetPlayState(players_[index], SL_PLAYSTATE_STOPPED);
    (*queues_[index])->Clear(queues_[index]);
    (*queues_[index])->Enqueue(queues_[index],
                               buffers_[index].data(),
                               static_cast<SLuint32>(buffers_[index].size() * sizeof(int16_t)));
    (*players_[index])->SetPlayState(players_[index], SL_PLAYSTATE_PLAYING);
}

void AudioEngine::setMusicEnabled(bool enabled) {
    musicEnabled_ = enabled;
}

bool AudioEngine::createEngine() {
    SLresult result = slCreateEngine(&engineObject_, 0, nullptr, 0, nullptr, nullptr);
    if (result != SL_RESULT_SUCCESS) {
        return false;
    }
    result = (*engineObject_)->Realize(engineObject_, SL_BOOLEAN_FALSE);
    if (result != SL_RESULT_SUCCESS) {
        return false;
    }
    result = (*engineObject_)->GetInterface(engineObject_, SL_IID_ENGINE, &engineEngine_);
    if (result != SL_RESULT_SUCCESS) {
        return false;
    }
    result = (*engineEngine_)->CreateOutputMix(engineEngine_, &outputMixObject_, 0, nullptr, nullptr);
    if (result != SL_RESULT_SUCCESS) {
        return false;
    }
    result = (*outputMixObject_)->Realize(outputMixObject_, SL_BOOLEAN_FALSE);
    return result == SL_RESULT_SUCCESS;
}

bool AudioEngine::createPlayer(int index) {
    SLDataLocator_AndroidSimpleBufferQueue locBufferQueue = {
            SL_DATALOCATOR_ANDROIDSIMPLEBUFFERQUEUE,
            1
    };
    SLDataFormat_PCM formatPcm = {
            SL_DATAFORMAT_PCM,
            1,
            SL_SAMPLINGRATE_44_1,
            SL_PCMSAMPLEFORMAT_FIXED_16,
            SL_PCMSAMPLEFORMAT_FIXED_16,
            SL_SPEAKER_FRONT_CENTER,
            SL_BYTEORDER_LITTLEENDIAN
    };
    SLDataSource audioSource = {&locBufferQueue, &formatPcm};

    SLDataLocator_OutputMix locOutputMix = {SL_DATALOCATOR_OUTPUTMIX, outputMixObject_};
    SLDataSink audioSink = {&locOutputMix, nullptr};

    const SLInterfaceID ids[] = {SL_IID_ANDROIDSIMPLEBUFFERQUEUE};
    const SLboolean required[] = {SL_BOOLEAN_TRUE};
    SLresult result = (*engineEngine_)->CreateAudioPlayer(engineEngine_,
                                                         &playerObjects_[index],
                                                         &audioSource,
                                                         &audioSink,
                                                         1,
                                                         ids,
                                                         required);
    if (result != SL_RESULT_SUCCESS) {
        return false;
    }
    result = (*playerObjects_[index])->Realize(playerObjects_[index], SL_BOOLEAN_FALSE);
    if (result != SL_RESULT_SUCCESS) {
        return false;
    }
    result = (*playerObjects_[index])->GetInterface(playerObjects_[index], SL_IID_PLAY, &players_[index]);
    if (result != SL_RESULT_SUCCESS) {
        return false;
    }
    result = (*playerObjects_[index])->GetInterface(playerObjects_[index],
                                                    SL_IID_ANDROIDSIMPLEBUFFERQUEUE,
                                                    &queues_[index]);
    return result == SL_RESULT_SUCCESS;
}

void AudioEngine::destroyPlayers() {
    for (auto& object : playerObjects_) {
        if (object != nullptr) {
            (*object)->Destroy(object);
            object = nullptr;
        }
    }
    players_.fill(nullptr);
    queues_.fill(nullptr);
}

void AudioEngine::buildBuffers() {
    buffers_[soundIndex(SoundId::Flap)] = makeTone(620.0f, 0.075f, 0.32f, true);
    buffers_[soundIndex(SoundId::Score)] = makeTone(980.0f, 0.11f, 0.28f, false);
    buffers_[soundIndex(SoundId::Hit)] = makeTone(160.0f, 0.18f, 0.38f, true);
}
