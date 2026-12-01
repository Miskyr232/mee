#pragma once

#include "mee/sound/sound-manager.hpp"
#include <raylib.h>
#include <vector>

struct EngineResources;

struct SoundCmd{
    SoundID id;
    float volume = 1.0f;
    float pitch = 1.0f;
    float pan = 0.5f;
};

class Sounder{
    std::vector<SoundCmd> cmds;
public:
    void play(SoundID id, float volume = 1.0f, float pitch = 1.0f, float pan = 0.5f);
    void flush(EngineResources& res);
};
