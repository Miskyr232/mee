#pragma once

#include "mee/ecs/serializer.hpp"
#include "mee/utils/vector.hpp"

struct CameraTargetTag{
    Vector2f offset;
};
SERIALIZE_COMPONENT(CameraTargetTag, offset)
