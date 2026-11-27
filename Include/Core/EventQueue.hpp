#pragma once
#include <string>
#include <vector>
#include <utility>
namespace rpg {
struct CombatEvent { std::string source, target; int damage; bool critical; };
class EventQueue {
    std::vector<CombatEvent> events_;
public:
    void publish(CombatEvent event) { events_.push_back(std::move(event)); }
    [[nodiscard]] std::vector<CombatEvent> drain() {
        return std::exchange(events_, {});
    }
};
}
