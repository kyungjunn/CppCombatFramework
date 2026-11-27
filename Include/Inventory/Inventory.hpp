#pragma once
#include <string>
#include <unordered_map>
namespace rpg {
class Inventory {
    std::unordered_map<std::string, unsigned> items_;
public:
    void add(const std::string& id, unsigned count = 1);
    bool remove(const std::string& id, unsigned count = 1);
    unsigned count(const std::string& id) const;
};
}
