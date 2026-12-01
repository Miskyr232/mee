#include "mee/components/core/transform.hpp"
#include "mee/components/physics/aabb-collider.hpp"
#include "mee/components/physics/rigidbody.hpp"
#include "mee/components/render/sprite.hpp"
#include "mee/core/engine.hpp"
#include "mee/ecs/ecs.hpp"
#include "mee/ecs/serializer.hpp"
#include "mee/engine-resources/engine-resources.hpp"
#include "mee/systems/render/render-sprite.hpp"
#include "mee/systems/physics/aabb-collision.hpp"
#include "mee/systems/physics/move.hpp"
#include "mee/systems/render/render-animation.hpp"
#include "mee/systems/render/play-animation.hpp"
#include "mee/utils/color.hpp"
#include "mee/utils/timer.hpp"
#include "mee/utils/vector.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct BirdComponent{
    std::string name;
};
SERIALIZE_COMPONENT(BirdComponent, name)

struct PipeComponent{
    int n;
};
SERIALIZE_COMPONENT(PipeComponent, n)

struct GravitableComponent{
    int n;
};
SERIALIZE_COMPONENT(GravitableComponent, n)

struct ScoredComponent{
    bool scored = false;
};
SERIALIZE_COMPONENT(ScoredComponent, scored)

void createPipes(ECS& ecs, EngineResources& res){
    float offset = res.random.getRandomInt(-100, 100);
    ecs.createEntity(
        PipeComponent{},
        TransformComponent{
            .pos = Vector2f(506, 230 + offset)
        },
        RigidbodyComponent{
            .invMass = 0
        },
        SpriteComponent{
            .texture = res.textureManager.loadTexture("examples/games/flappy-bird/assets/sprites/pipe.png"),
            .zIndex = 10
        },
        AABBColliderComponent{
            .halfSize = Vector2f(26, 160)
        },
        ScoredComponent{}
    );
    ecs.createEntity(
        PipeComponent{},
        TransformComponent{
            .pos = Vector2f(506, -230 + offset)
        },
        RigidbodyComponent{
            .invMass = 0
        },
        SpriteComponent{
            .texture = res.textureManager.loadTexture("examples/games/flappy-bird/assets/sprites/pipe.png"),
            .offset = Vector2f(0, -320),
            .tileSize = Vector2f(1, -1),
            .zIndex = 10
        },
        AABBColliderComponent{
            .halfSize = Vector2f(26, 160)
        }
    );
}

void restart(ECS& ecs, EngineResources& res){
    ecs.view<PipeComponent>(
        [&](Entity e, PipeComponent& p){
            ecs.removeEntity(e);
        }
    );
}

int main(){
    Engine w;
    w.config.window.targetFPS = 60;
    w.config.debug.enabled = true;
    w.config.debug.showFPS = true;
    w.config.debug.showProfiler = false;
    w.config.debug.contrastColor = Color4f::Black();
    w.res.camera.zoom = 2.0f;
    static bool gameOver = false;
    static int score = 0;
    static int best = 0;
    w.init();
    w.ecs.createEntity(
        BirdComponent{
            "ticket"
        },
        TransformComponent{},
        RigidbodyComponent{},
        GravitableComponent{},
        // AnimationComponent{
        //     .animation = {
        //         .textures = {
        //             w.res.textureManager.loadTexture("examples/games/flappy-bird/assets/sprites/bird/1.png"),
        //             w.res.textureManager.loadTexture("examples/games/flappy-bird/assets/sprites/bird/2.png"),
        //             w.res.textureManager.loadTexture("examples/games/flappy-bird/assets/sprites/bird/3.png"),
        //             w.res.textureManager.loadTexture("examples/games/flappy-bird/assets/sprites/bird/4.png")
        //         },
        //         .currentTextureIndex = 0,
        //         .nextFrameTimer = {
        //             .duration = 0.1f
        //         },
        //         .mode = PlaybackMode::Loop,
        //     },
        //     .zIndex = 10
        // },
        SpriteComponent{
            .texture = w.res.textureManager.loadTexture("examples/games/flappy-bird/assets/sprites/bird/1.png")
        },
        AABBColliderComponent{
            .halfSize = Vector2f(17, 12)
        }
    );
    w.pipeline.onStart(
        [&](ECS& ecs, EngineResources& res){
            std::ifstream file("examples/games/flappy-bird/data.dat", std::ios::binary | std::ios::ate);
            if(!file){
                return;
            }
            std::vector<std::uint8_t> data(static_cast<std::size_t>(file.tellg()));
            file.seekg(0);
            file.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size()));
            ecs.deserializeAll(data.data(), data.size());
        }
    );
    createPipes(w.ecs, w.res);
    w.pipeline.onUpdate(
        [&](ECS& ecs, EngineResources& res, float dt){
            ecs.view<RigidbodyComponent, GravitableComponent>(
                [&](Entity e, RigidbodyComponent& rb, GravitableComponent& g){
                    rb.velocity.y += 980 * dt;
                }
            );
        }
    );
    w.pipeline.onUpdate(moveSystem);
    w.pipeline.onUpdate(
        [&](ECS& ecs, EngineResources& res, float dt){
            ecs.view<TransformComponent, BirdComponent>(
                [&](Entity e, TransformComponent& tr, BirdComponent& b){
                    if(tr.rotation < 90)
                        tr.rotation += 90 * dt;
                }
            );
        }
    );
    w.pipeline.onUpdate(
        [&](ECS& ecs, EngineResources& res, float dt){
            ecs.view<RigidbodyComponent, TransformComponent, BirdComponent>(
                [&](Entity e, RigidbodyComponent& rb, TransformComponent& tr, BirdComponent& b){
                    if(res.input.isKeyPressed(KEY_SPACE) && !gameOver){
                        rb.velocity.y = -450;
                        tr.rotation = -30;
                        res.sounder.play(res.soundManager.loadSound("examples/games/flappy-bird/assets/sounds/bird/wing.wav"), 0.5f);
                    }
                }
            );
        }
    );
    w.pipeline.onUpdate(
        [&](ECS& ecs, EngineResources& res, float dt){
            if(gameOver && res.input.isKeyPressed(KEY_R)){
                restart(ecs, res);
                gameOver = false;
                if(score > best){
                    best = score;
                }
                score = 0;
            }
        }
    );
    w.pipeline.onUpdate(
        [&](ECS& ecs, EngineResources& res, float dt){
            ecs.view<TransformComponent, PipeComponent>(
                [&](Entity e, TransformComponent& tr, PipeComponent& pipe){
                    if(gameOver)
                        return;
                    tr.pos.x -= 200 * dt;
                }
            );
        }
    );
    w.pipeline.onUpdate(
        [&](ECS& ecs, EngineResources& res, float dt){
            ecs.view<TransformComponent, PipeComponent>(
                [&](Entity e, TransformComponent& tr, PipeComponent& pipe){
                    if(tr.pos.x < -506){
                        ecs.removeEntity(e);
                    }
                }
            );
        }
    );
    w.pipeline.onUpdate(
        [&](ECS& ecs, EngineResources& res, float dt){
            static Timer spawnPipeTimer = {.duration = 1.5f};
            if(!gameOver && spawnPipeTimer.update(dt)){
                createPipes(ecs, res);
            }
        }
    );
    w.pipeline.onUpdate(
        [&](ECS& ecs, EngineResources& res, float dt){
            ecs.view<TransformComponent, BirdComponent>(
                [&](Entity bird, TransformComponent& birdTr, BirdComponent& b){
                    ecs.view<TransformComponent, ScoredComponent>(
                        [&](Entity e, TransformComponent& tr, ScoredComponent& s){
                            if(birdTr.pos.x > tr.pos.x && !s.scored && !gameOver){
                                s.scored = true;
                                res.sounder.play(res.soundManager.loadSound("examples/games/flappy-bird/assets/sounds/bird/point.wav"), 0.3f);
                                score++;
                            }
                        }
                    );
                }
            );
        }
    );
    w.res.collisionSignal.connect(
        [&](Entity a, Entity b){
            if((w.ecs.hasComponent<PipeComponent>(a) && w.ecs.hasComponent<BirdComponent>(b)) || (w.ecs.hasComponent<PipeComponent>(b) && w.ecs.hasComponent<BirdComponent>(a))){
                gameOver = true;
                w.res.sounder.play(w.res.soundManager.loadSound("examples/games/flappy-bird/assets/sounds/bird/die.wav"));
            }
        }
    );
    w.pipeline.onUpdate(aabbCollideSystem);
    w.pipeline.onUpdate(playAnimationSystem);
    w.pipeline.onDraw(renderSpriteSystem);
    w.pipeline.onDraw(renderAnimationSystem);
    w.pipeline.onDraw(
        [&](ECS& ecs, EngineResources& res){
            res.renderer.renderTexture(
                {
                    res.textureManager.loadTexture("examples/games/flappy-bird/assets/sprites/game/background.png"),
                    Vector2f(0, 0),
                    Vector2f(1.2f, 1.2f),
                    Vector2f(0.5f, 0.5f),
                    0.0f,
                    Color4f::White(),
                    Vector2f(5, 1)
                },
                -10
            );
        }
    );
    w.pipeline.onDraw(
        [&](ECS& ecs, EngineResources& res){
            if(gameOver){
                res.renderer.renderTexture(
                    {
                        w.res.textureManager.loadTexture("examples/games/flappy-bird/assets/sprites/game/gameover.png")
                    }
                );
            }
            res.renderer.renderText(
                {
                    std::to_string(score),
                    Vector2f(0, -100),
                    100,
                    Color4f(1.0f, 1.0f, 1.0f, 0.5f)
                },
                0
            );
            res.renderer.renderText(
                {
                    std::to_string(best),
                    Vector2f(0, 0),
                    100,
                    Color4f(1.0f, 1.0f, 1.0f, 0.5f)
                },
                0
            );
        }
    );
    w.res.engineEnd.connect(
        [&](){
            std::vector<uint8_t> data;
            std::ofstream file("examples/games/flappy-bird/data.dat", std::ios::binary);
            w.ecs.serializeAll(data);
            file.write(reinterpret_cast<const char*>(data.data()), data.size());
        }
    );
    w.run();
}
