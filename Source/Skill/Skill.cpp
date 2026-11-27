#include "Skill/Skill.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
namespace rpg {
void PowerStrike::apply(Combat& combat, Character& source, Character& target) const {
    combat.hit(source, target, 15, 0.2);
}
void Recover::apply(Combat&, Character& source, Character&) const { source.heal(25); }
Skill::Skill(std::unique_ptr<SkillEffect> effect, double cooldown)
 : effect_(std::move(effect)), cooldown_(cooldown) {
    if (!effect_ || !std::isfinite(cooldown) || cooldown < 0) throw std::invalid_argument("Invalid skill");
}
bool Skill::cast(Combat& combat, Character& source, Character& target) {
    if (!source.alive() || !target.alive() || remaining_ > 0) return false;
    effect_->apply(combat, source, target);
    remaining_ = cooldown_;
    return true;
}
void Skill::tick(double seconds) {
    if (!std::isfinite(seconds) || seconds < 0) throw std::invalid_argument("Invalid delta time");
    remaining_ = std::max(0.0, remaining_ - seconds);
}
}
