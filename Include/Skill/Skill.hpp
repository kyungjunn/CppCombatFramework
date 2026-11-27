#pragma once
#include "Combat/Combat.hpp"
#include <memory>
namespace rpg {
class SkillEffect {
public:
    virtual ~SkillEffect() = default;
    virtual void apply(Combat&, Character&, Character&) const = 0;
};
class PowerStrike final : public SkillEffect {
public:
    void apply(Combat&, Character&, Character&) const override;
};
class Recover final : public SkillEffect {
public:
    void apply(Combat&, Character&, Character&) const override;
};
class Skill {
    std::unique_ptr<SkillEffect> effect_;
    double cooldown_, remaining_{0};
public:
    Skill(std::unique_ptr<SkillEffect>, double cooldown);
    bool cast(Combat&, Character&, Character&);
    void tick(double seconds);
    double remaining() const noexcept { return remaining_; }
};
}
