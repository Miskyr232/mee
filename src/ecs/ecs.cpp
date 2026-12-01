#include <mee/ecs/ecs.hpp>
#include <cassert>
#include <cstdint>

Entity ECS::createEntity(){
    if(!freeList.empty()){
        auto i = freeList.back();
        freeList.pop_back();
        slots[i].alive = true;
        return {i, slots[i].generation};
    }
    slots.push_back({0, true});
    return {static_cast<uint32_t>(slots.size() - 1), 0};
}

void ECS::removeEntity(Entity e){
    if(!isAlive(e) || e == Entity::Invalid())
        return;
    for(auto& storage : storages){
        storage->erase(e);
    }
    slots[e.index].alive = false;
    slots[e.index].generation++;
    freeList.push_back(e.index);
}

bool ECS::isAlive(Entity e) const {
    return e.index < slots.size()
        && slots[e.index].generation == e.generation
        && slots[e.index].alive;
}

void ECS::serializeAll(std::vector<uint8_t>& out){
    out.clear();
    view<>([&](Entity e) {
        std::vector<std::uint8_t> entityBytes;
        serializeEntity(e, entityBytes);

        if (entityBytes.empty()) {
            return;
        }

        const std::uint32_t len = static_cast<std::uint32_t>(entityBytes.size());
        serializeValue(len, out);

        const std::size_t oldSize = out.size();
        out.resize(oldSize + entityBytes.size());
        std::memcpy(out.data() + oldSize, entityBytes.data(), entityBytes.size());
    });
}
void ECS::deserializeAll(const uint8_t* data, std::size_t size, bool clearExisting){
    if (!data || size == 0) {
        return;
    }

    if (clearExisting) {
        std::vector<Entity> existing;
        view<>([&](Entity e) {
            existing.push_back(e);
        });
        for (Entity e : existing) {
            removeEntity(e);
        }
    }

    const std::uint8_t* cur = data;
    const std::uint8_t* end = data + size;

    while (static_cast<std::size_t>(end - cur) >= sizeof(std::uint32_t)) {
        std::uint32_t len = 0;
        std::memcpy(&len, cur, sizeof(len));
        cur += sizeof(len);

        if (static_cast<std::size_t>(end - cur) < len) {
            break;
        }

        deserializeEntity(cur, len);
        cur += len;
    }
}
