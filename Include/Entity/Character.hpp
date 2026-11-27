#pragma once
#include <string>
namespace rpg {
struct Stats { int maxHp{100}; int attack{20}; int defense{5}; };
class Character {
    std::string name_;
    Stats stats_;
    int hp_;
public:
    Character(std::string name, Stats stats);
    const std::string& name() const noexcept { return name_; }
    const Stats& stats() const noexcept { return stats_; }
    int hp() const noexcept { return hp_; }
    bool alive() const noexcept { return hp_ > 0; }
    int damage(int amount) noexcept;
    int heal(int amount) noexcept;
};
}
