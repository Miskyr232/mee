#pragma once

#include "mee/core/engine.hpp"
#include "mee/core/pipeline.hpp"
#include "mee/core/signal.hpp"

#include "mee/core/config/debug-config.hpp"
#include "mee/core/config/engine-config.hpp"
#include "mee/core/config/window-config.hpp"

#include "mee/ecs/ecs.hpp"
#include "mee/ecs/type.hpp"

#include "mee/components/core/transform.hpp"
#include "mee/components/core/lifetime.hpp"

#include "mee/components/physics/aabb-collider.hpp"
#include "mee/components/physics/circle-collider.hpp"
#include "mee/components/physics/rigidbody.hpp"

#include "mee/components/render/animation.hpp"
#include "mee/components/render/camera-target.hpp"
#include "mee/components/render/rectangle-shape.hpp"
#include "mee/components/render/sprite.hpp"

#include "mee/components/sound/audio-source.hpp"

#include "mee/components/tags/camera-target.hpp"

#include "mee/engine-resources/background.hpp"
#include "mee/engine-resources/camera.hpp"
#include "mee/engine-resources/engine-resources.hpp"
#include "mee/engine-resources/input-state.hpp"

#include "mee/render/particle-manager.hpp"
#include "mee/render/render-command.hpp"
#include "mee/render/renderer.hpp"
#include "mee/render/texture-manager.hpp"

#include "mee/sound/sound-manager.hpp"
#include "mee/sound/sounder.hpp"

#include "mee/systems/core/lifetime.hpp"

#include "mee/systems/physics/aabb-collision.hpp"
#include "mee/systems/physics/move.hpp"
#include "mee/systems/physics/physics.hpp"

#include "mee/systems/render/camera-target.hpp"
#include "mee/systems/render/play-animation.hpp"
#include "mee/systems/render/render-animation.hpp"
#include "mee/systems/render/render-sprite.hpp"

#include "mee/utils/color.hpp"
#include "mee/utils/math.hpp"
#include "mee/utils/profiler.hpp"
#include "mee/utils/random.hpp"
#include "mee/utils/rect.hpp"
#include "mee/utils/resource-manager.hpp"
#include "mee/utils/sparse-set.hpp"
#include "mee/utils/text.hpp"
#include "mee/utils/time-measure.hpp"
#include "mee/utils/timer.hpp"
#include "mee/utils/vector.hpp"
