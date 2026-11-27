#include "Core/MonsterAI.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace rpg {
void MonsterAI::tick(Combat& combat, Character& monster, Character& target, double distance, double dt) {
    if (!std::isfinite(distance) || distance < 0 || !std::isfinite(dt) || dt < 0)
        throw std::invalid_argument("Invalid AI input");
    cooldown_ = std::max(0.0, cooldown_ - dt);
    if (!monster.alive()) state_ = State::Dead;
    else if (!target.alive() || distance > 10) state_ = State::Idle;
    else if (distance > 2) state_ = State::Chase;
    else {
        state_ = State::Attack;
        if (cooldown_ == 0) { combat.hit(monster, target); cooldown_ = 1; }
    }
}
}
