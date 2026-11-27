#pragma once
#include "Combat/Combat.hpp"
namespace rpg {
enum class State { Idle, Chase, Attack, Dead };
class MonsterAI {
    State state_{State::Idle};
    double cooldown_{0};
public:
    State state() const noexcept { return state_; }
    void tick(Combat&, Character& monster, Character& target, double distance, double dt);
};
}
