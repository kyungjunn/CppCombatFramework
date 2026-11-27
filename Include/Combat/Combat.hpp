#pragma once
#include "Entity/Character.hpp"
#include "Core/EventQueue.hpp"
#include <random>
namespace rpg {
class Combat {
    EventQueue& events_;
    std::mt19937 rng_;
public:
    explicit Combat(EventQueue& events, unsigned seed = 42) : events_(events), rng_(seed) {}
    int hit(const Character& source, Character& target, int bonus = 0, double critChance = 0.0);
};
}
