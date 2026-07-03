#include <jni.h>
#include <memory>
#include "core/Game.h"

namespace {
std::unique_ptr<Game> gGame;
JavaVM* gVm = nullptr;
jobject gActivity = nullptr;

JNIEnv* envForThread() {
    JNIEnv* env = nullptr;
    if (gVm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) == JNI_OK) {
        return env;
    }
    return nullptr;
}

void persistHighScoreIfNeeded() {
    if (!gGame || !gGame->hasNewHighScore() || gActivity == nullptr) {
        return;
    }

    JNIEnv* env = envForThread();
    if (env == nullptr) {
        return;
    }

    const jclass cls = env->GetObjectClass(gActivity);
    const jmethodID method = env->GetMethodID(cls, "saveHighScoreFromNative", "(I)V");
    if (method != nullptr) {
        env->CallVoidMethod(gActivity, method, gGame->highScore());
        gGame->clearHighScoreDirty();
    }
    env->DeleteLocalRef(cls);
}
}

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void*) {
    gVm = vm;
    return JNI_VERSION_1_6;
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_NativeRenderer_nativeInit(JNIEnv*, jclass) {
    if (!gGame) {
        gGame = std::make_unique<Game>();
    }
    gGame->init();
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_NativeRenderer_nativeResize(JNIEnv*, jclass, jint width, jint height) {
    if (gGame) {
        gGame->resize(width, height);
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_NativeRenderer_nativeRender(JNIEnv*, jclass) {
    if (gGame) {
        gGame->render();
        persistHighScoreIfNeeded();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_NativeRenderer_nativeTouch(JNIEnv*, jclass, jfloat x, jfloat y) {
    if (gGame) {
        gGame->touch(x, y);
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_NativeRenderer_nativeStartGame(JNIEnv*, jclass, jboolean ranked) {
    if (!gGame) {
        gGame = std::make_unique<Game>();
    }
    if (ranked == JNI_TRUE) {
        gGame->startRanked();
    } else {
        gGame->startClassic();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_NativeRenderer_nativeSetSkin(JNIEnv*, jclass, jint skin) {
    if (!gGame) {
        gGame = std::make_unique<Game>();
    }
    gGame->setSkin(skin);
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_MainActivity_nativeSetHighScore(JNIEnv* env, jobject activity, jint score) {
    if (gActivity == nullptr) {
        gActivity = env->NewGlobalRef(activity);
    }
    if (!gGame) {
        gGame = std::make_unique<Game>();
    }
    gGame->setHighScore(score);
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_MainActivity_nativeOnPause(JNIEnv*, jclass) {
    if (gGame) {
        gGame->pause();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_flappycpp_MainActivity_nativeOnResume(JNIEnv*, jclass) {
    if (gGame) {
        gGame->resume();
    }
}
