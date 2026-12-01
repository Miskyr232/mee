#pragma once

#include "mee/utils/color.hpp"

struct DebugConfig{
    Color4f contrastColor = Color4f::White();
    bool enabled = false;

    bool showFPS = false;
    bool showColliders = false;
    bool showEntityCount = false;
    bool showProfiler = false;
    bool showRenderCalls = false;
};
