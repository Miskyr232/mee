#include <mee/components/render/sprite.hpp>
#include <mee/components/core/transform.hpp>
#include <mee/engine-resources/engine-resources.hpp>
#include <raylib.h>
#include <mee/systems/render/render-sprite.hpp>

void renderSpriteSystem(ECS& ecs, EngineResources& res) {
    ecs.view<TransformComponent, SpriteComponent>([&](Entity e, TransformComponent& t, SpriteComponent& s) {
        Texture2D texture = res.textureManager.getTexture(s.texture);
        res.renderer.renderTexture(
            {
                s.texture,
                t.pos + s.offset,
                t.scale * s.scale,
                Vector2f(0.5f, 0.5f),
                t.rotation,
                Color4f::White(),
                s.tileSize
            },
            s.zIndex,
            s.layer,
            false
        );
    });
}

