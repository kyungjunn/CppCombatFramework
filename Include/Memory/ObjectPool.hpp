#pragma once
#include <array>
#include <optional>
#include <cstddef>
#include <cstdint>
#include <utility>
namespace rpg {
// Fixed-capacity, single-threaded pool. Handles reject stale generations.
template<class T, std::size_t N>
class ObjectPool {
    struct Slot { std::optional<T> value; std::uint64_t generation{1}; };
    std::array<Slot,N> slots_{};
    std::array<std::size_t,N> free_{};
    std::size_t available_{N};
public:
    struct Handle { std::size_t index; std::uint64_t generation; };
    ObjectPool() { for (std::size_t i=0;i<N;++i) free_[i]=N-1-i; }
    ObjectPool(const ObjectPool&) = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;
    template<class... Args>
    std::optional<Handle> acquire(Args&&... args) {
        if (!available_) return std::nullopt;
        auto index = free_[available_-1];
        auto& slot = slots_[index];
        slot.value.emplace(std::forward<Args>(args)...);
        --available_;
        return Handle{index,slot.generation};
    }
    T* get(Handle h) noexcept {
        if (h.index >= N) return nullptr;
        auto& slot = slots_[h.index];
        return slot.generation == h.generation && slot.value ? &*slot.value : nullptr;
    }
    bool release(Handle h) {
        if (!get(h)) return false;
        auto& slot=slots_[h.index];
        slot.value.reset();
        ++slot.generation;
        free_[available_++]=h.index;
        return true;
    }
};
}
