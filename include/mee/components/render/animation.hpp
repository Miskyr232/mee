#pragma once

#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>
#include "mee/render/texture-manager.hpp"
#include "mee/utils/timer.hpp"

enum class PlaybackMode {
    None,
    Once,
    Loop,
    PingPong
};

struct Animation{
    std::vector<TextureID> textures;
    size_t currentTextureIndex = -1;
    Timer nextFrameTimer;
    PlaybackMode mode;
};

struct AnimationComponent{
    Animation animation;

    float zIndex;
    int8_t layer;
    bool isUI;
};

struct MultiAnimationComponent{
    std::unordered_map<std::string, Animation> animations;
    std::string currentAnimation;

    float zIndex;
    int8_t layer;
    bool isUI;
};
