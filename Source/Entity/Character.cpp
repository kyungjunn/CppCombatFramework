#include "Entity/Character.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>
namespace rpg {
Character::Character(std::string name, Stats stats)
 : name_(std::move(name)), stats_(stats), hp_(stats.maxHp) {
    if (stats.maxHp <= 0 || stats.attack < 0 || stats.defense < 0)
        throw std::invalid_argument("Invalid stats");
}
int Character::damage(int amount) noexcept {
    const int applied = std::clamp(amount, 0, hp_);
    hp_ -= applied;
    return applied;
}
int Character::heal(int amount) noexcept {
    if (!alive()) return 0;
    const int applied = std::clamp(amount, 0, stats_.maxHp - hp_);
    hp_ += applied;
    return applied;
}
}
