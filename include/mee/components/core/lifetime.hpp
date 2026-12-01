#pragma once

#include "mee/ecs/serializer.hpp"

struct LifetimeCompnent{
    float lifetime = 1.0f;
    float elapsed = 0.0f;
};
SERIALIZE_COMPONENT(LifetimeCompnent, lifetime, elapsed)
