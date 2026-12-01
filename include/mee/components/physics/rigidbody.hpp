#pragma once

#include "mee/ecs/serializer.hpp"
#include <mee/utils/vector.hpp>
#include <raylib.h>

struct RigidbodyComponent{
    Vector2d velocity = Vector2d::zero();
    Vector2d acceleration = Vector2d::zero();
    Vector2d forceAccumulator = Vector2d::zero();

    float mass = 1.0f;
    float angularVelocity = 0.0f;
    float drag = 0.5f;

    float friction = 0.8f;

    float invMass = 1.0f;

    double restitution = 1.0;
};
SERIALIZE_COMPONENT(RigidbodyComponent, velocity, acceleration, forceAccumulator, mass, angularVelocity, drag, friction, invMass, restitution)
