#pragma once

#include <cstdint>
#include <mee/render/texture-manager.hpp>
#include <mee/utils/vector.hpp>
#include "mee/ecs/serializer.hpp"

struct SpriteComponent{
    TextureID texture;
    Vector2f offset = Vector2f(0.0f, 0.0f);
    Vector2f scale = Vector2f(1.0f, 1.0f);
    Vector2f tileSize = Vector2f(1.0f, 1.0f);
    bool flipX = false;
    bool flipY = false;
    float zIndex = 0;
    int8_t layer = 0;
};
SERIALIZE_COMPONENT(SpriteComponent, texture, offset, scale, tileSize, flipX, flipY, zIndex, layer)
