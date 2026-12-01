#pragma once

#include "mee/ecs/type.hpp"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <limits>
#include <memory>
#include <utility>
#include <vector>
#include <type_traits>
#include "serializer.hpp"

inline constexpr std::size_t nopos = static_cast<std::size_t>(-1);

struct Entity{
    std::uint32_t index;
    std::uint32_t generation;
    bool operator==(const Entity&) const = default;
    static constexpr Entity Invalid() {
        return {
            std::numeric_limits<uint32_t>::max(),
            0
        };
    }
};

struct Slot{
    std::uint32_t generation = 0;
    bool alive = true;
};

class StorageBase{
public:
    virtual ~StorageBase() = default;
    virtual void erase(Entity e) = 0;
    virtual std::size_t size() const = 0;
    virtual const std::vector<Entity>& getOwners() const = 0;
    virtual bool serializeTo(Entity e, std::vector<std::uint8_t>& out) const{
        return true;
    }
    virtual bool deserializeFrom(Entity e, const std::uint8_t*& cur, const std::uint8_t* end){
        return false;
    }
};

template<typename T>
class Storage : public StorageBase{
public:
    std::vector<T> dense;
    std::vector<Entity> owners;
    std::vector<std::size_t> sparse;

    void add(Entity e, T value){
        if(has(e)){
            dense[sparse[e.index]] = std::move(value);
            return;
        }
        if(e.index >= sparse.size()){
            sparse.resize(static_cast<std::size_t>(e.index + 1), nopos);
        }
        sparse[e.index] = dense.size();
        dense.push_back(std::move(value));
        owners.push_back(e);
    }
    bool has(Entity e) const{
        return e.index < sparse.size()
            && sparse[e.index] != nopos
            && owners[sparse[e.index]] == e;
    }
    T& get(Entity e){
        assert(has(e));
        return dense[sparse[e.index]];
    }
    bool serializeTo(Entity e, std::vector<std::uint8_t>& out) const override {
        if constexpr (!isComponentSerializable<T>) {
            (void)e;
            (void)out;
            return false;
        } else {
            if (!has(e)) return false;
            const T& comp = dense[sparse[e.index]];
            writeComponentData<T>(comp, out);
            return true;
        }
    }

    bool deserializeFrom(Entity e, const std::uint8_t*& cur, const std::uint8_t* end) override {
        if constexpr (!isComponentSerializable<T>) {
            (void)e;
            (void)cur;
            (void)end;
            return false;
        } else {
            T value{};
            if (!readComponentData<T>(cur, end, value)) {
                return false;
            }
            add(e, std::move(value));
            return true;
        }
    }
    void erase(Entity e) override{
        if(!has(e))
            return;
        auto pos = sparse[e.index];
        auto last = dense.size() - 1;
        if(pos != last){
            dense[pos] = std::move(dense[last]);
            owners[pos] = owners[last];
            sparse[owners[pos].index] = pos;
        }
        dense.pop_back();
        owners.pop_back();
        sparse[e.index] = nopos;
    }
    std::size_t size() const override{
        return dense.size();
    }
    const std::vector<Entity>& getOwners() const override{
        return owners;
    }
};

class ECS{
    std::vector<Slot> slots;
    std::deque<std::vector<Entity>> iterBufs;
    int viewDepth = 0;
    std::vector<uint32_t> freeList;

    std::vector<std::unique_ptr<StorageBase>> storages;

    template<typename T>
    Storage<T>& storage(){
        const std::size_t id = mee::detail::typeId<T>();
        if(id >= storages.size()){
            storages.resize(id + 1);
        }
        auto& ptr = storages[id];
        if(!ptr) ptr = std::make_unique<Storage<T>>();
        return static_cast<Storage<T>&>(*ptr);
    }
    std::vector<Entity>& iterBuf(){
        while(viewDepth >= static_cast<int>(iterBufs.size()))
            iterBufs.emplace_back();
        return iterBufs[static_cast<std::size_t>(viewDepth)];
    }
    public:
    template<typename... Components>
    Entity createEntity(Components&&... comps) {
        Entity e = createEntity();
        (addComponent(e, std::forward<Components>(comps)), ...);
        return e;
    }
    Entity createEntity();
    void removeEntity(Entity e);
    bool isAlive(Entity e) const;
    void serializeAll(std::vector<uint8_t>& out);
    void deserializeAll(const uint8_t* data, std::size_t size, bool clearExisting = true);

    template<typename T>
    void addComponent(Entity e, T c){
        if(e == Entity::Invalid() || !isAlive(e))
            return;
        storage<T>().add(e, std::move(c));
    }

    template<typename T>
    void addComponent(Entity e){
        if(e == Entity::Invalid() || !isAlive(e))
            return;
        T value;
        storage<T>().add(e, std::move(value));
    }

    template<typename T>
    T& getComponent(Entity e){
        return storage<T>().get(e);
    }

    template<typename T>
    bool hasComponent(Entity e){
        return storage<T>().has(e);
    }

    template<typename T>
    void removeComponent(Entity e){
        storage<T>().erase(e);
    }

    template<typename... Cs, typename F>
    void view(F&& f){
        auto& buf = iterBuf();

        ++viewDepth;

        if constexpr(sizeof...(Cs) == 0){
            for (std::uint32_t idx = 0; idx < static_cast<std::uint32_t>(slots.size()); ++idx) {
                const Slot& sl = slots[idx];
                if (!sl.alive) continue;

                Entity e{ idx, sl.generation };
                if (isAlive(e)) {
                    buf.push_back(e);
                }
            }
            for (Entity e : buf) {
                if (isAlive(e)) {
                    f(e);
                }
            }
            return;
        }
        StorageBase* bases[] = { &storage<Cs>()... };

        std::size_t min = 0;
        for(std::size_t k = 1; k < sizeof...(Cs); ++k)
            if(bases[k]->size() < bases[min]->size()) min = k;

        buf.assign(bases[min]->getOwners().begin(), bases[min]->getOwners().end());

        auto sets = std::tuple<Storage<Cs>*...>{ &storage<Cs>()... };

        if constexpr (std::is_invocable_v<F, Entity, Cs&...>) {
            for(Entity e : buf){
                if(!isAlive(e)) continue;
                if(!(std::get<Storage<Cs>*>(sets)->has(e) && ...)) continue;
                f(e, std::get<Storage<Cs>*>(sets)->dense[
                        std::get<Storage<Cs>*>(sets)->sparse[e.index]]...);
            }
        } else {
            for(Entity e : buf){
                if(isAlive(e) && (std::get<Storage<Cs>*>(sets)->has(e) && ...))
                    f(e);
            }
        }
        --viewDepth;
    }
    void serializeEntity(Entity e, std::vector<std::uint8_t>& out) const {
        if (e == Entity::Invalid() || !isAlive(e)) return;

        struct Block {
            std::size_t typeId;
            std::vector<std::uint8_t> bytes;
        };
        std::vector<Block> blocks;

        for (std::size_t id = 0; id < storages.size(); ++id) {
            const auto& st = storages[id];
            if (!st) continue;

            Block blk;
            blk.typeId = id;
            if (st->serializeTo(e, blk.bytes)) {
                blocks.push_back(std::move(blk));
            }
        }

        const std::uint32_t count = static_cast<std::uint32_t>(blocks.size());
        serializeValue(count, out);

        for (const auto& blk : blocks) {
            serializeValue(blk.typeId, out);
            const std::uint32_t sz = static_cast<std::uint32_t>(blk.bytes.size());
            serializeValue(sz, out);
            if (sz > 0) {
                const std::size_t old = out.size();
                out.resize(old + sz);
                std::memcpy(out.data() + old, blk.bytes.data(), sz);
            }
        }
    }
    Entity deserializeEntity(const std::uint8_t* data, std::size_t size) {
        if (!data || size == 0) {
            return Entity::Invalid();
        }

        const std::uint8_t* cur = data;
        const std::uint8_t* end = data + size;

        std::uint32_t componentCount = 0;
        if (!deserializeValue(cur, end, componentCount)) {
            return Entity::Invalid();
        }

        Entity e = createEntity();

        for (std::uint32_t i = 0; i < componentCount; ++i) {
            std::size_t typeId = 0;
            std::uint32_t byteSize = 0;

            if (!deserializeValue(cur, end, typeId) || !deserializeValue(cur, end, byteSize)) {
                removeEntity(e);
                return Entity::Invalid();
            }

            if (static_cast<std::size_t>(end - cur) < byteSize) {
                removeEntity(e);
                return Entity::Invalid();
            }

            const std::uint8_t* compCur = cur;
            const std::uint8_t* compEnd = cur + byteSize;
            cur += byteSize;

            if (typeId < storages.size() && storages[typeId]) {
                if (!storages[typeId]->deserializeFrom(e, compCur, compEnd)) {
                    removeEntity(e);
                    return Entity::Invalid();
                }
            }
        }

        return e;
    }
};
