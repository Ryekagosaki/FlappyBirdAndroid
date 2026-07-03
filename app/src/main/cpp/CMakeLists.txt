cmake_minimum_required(VERSION 3.22.1)
project(flappycpp)

add_library(flappycpp SHARED
        native_bridge.cpp
        core/AudioEngine.cpp
        core/Game.cpp
        core/Renderer.cpp
        core/TextureAtlas.cpp
        core/ParticleSystem.cpp
        core/RankingSystem.cpp
        core/StorageManager.cpp
        core/ShopSystem.cpp
        core/BadgeRenderer.cpp)

target_include_directories(flappycpp PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/core)

target_link_libraries(flappycpp
        android
        log
        GLESv3
        OpenSLES)