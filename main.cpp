#include "Skill/Skill.hpp"
#include "Core/MonsterAI.hpp"
#include <iostream>
int main() {
    rpg::EventQueue events;
    rpg::Combat combat(events);
    rpg::Character player("Warrior",{120,25,8}), monster("Slime",{80,16,3});
    rpg::Skill strike(std::make_unique<rpg::PowerStrike>(),2);
    rpg::MonsterAI ai;
    for (int frame=0;frame<20 && player.alive() && monster.alive();++frame) {
        if (!strike.cast(combat,player,monster)) combat.hit(player,monster);
        ai.tick(combat,monster,player,1,1);
        strike.tick(1);
        for (const auto& event : events.drain())
            std::cout << event.source << " -> " << event.target << ": " << event.damage << (event.critical?" CRIT":"") << '\n';
    }
    std::cout << "Player HP: " << player.hp() << ", Monster HP: " << monster.hp() << '\n';
}
