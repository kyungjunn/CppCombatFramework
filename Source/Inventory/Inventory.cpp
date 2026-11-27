#include "Inventory/Inventory.hpp"
#include <limits>
#include <stdexcept>
namespace rpg {
void Inventory::add(const std::string& id, unsigned amount) {
    if (id.empty() || amount == 0) throw std::invalid_argument("Invalid item");
    if (amount > std::numeric_limits<unsigned>::max() - count(id)) throw std::overflow_error("Item count");
    items_[id] += amount;
}
bool Inventory::remove(const std::string& id, unsigned amount) {
    auto it = items_.find(id);
    if (amount == 0 || it == items_.end() || it->second < amount) return false;
    it->second -= amount;
    if (!it->second) items_.erase(it);
    return true;
}
unsigned Inventory::count(const std::string& id) const {
    auto it = items_.find(id);
    return it == items_.end() ? 0 : it->second;
}
}
