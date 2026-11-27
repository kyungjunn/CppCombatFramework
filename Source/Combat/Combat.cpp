#include "Combat/Combat.hpp"
#include <algorithm>
#include <limits>
#include <cmath>
#include <stdexcept>
namespace rpg {
int Combat::hit(const Character& source, Character& target, int bonus, double critChance) {
    if (!std::isfinite(critChance) || critChance < 0 || critChance > 1)
        throw std::invalid_argument("Invalid critical chance");
    if (!source.alive() || !target.alive()) return 0;
    const bool critical = std::bernoulli_distribution(critChance)(rng_);
    long long raw = std::max(1LL, static_cast<long long>(source.stats().attack) + bonus - target.stats().defense);
    if (critical) raw *= 2;
    int applied = target.damage(static_cast<int>(std::min(raw, static_cast<long long>(std::numeric_limits<int>::max()))));
    events_.publish({source.name(), target.name(), applied, critical});
    return applied;
}
}
