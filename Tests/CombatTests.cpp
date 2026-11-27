#include "Skill/Skill.hpp"
#include "Core/MonsterAI.hpp"
#include "Inventory/Inventory.hpp"
#include "Memory/ObjectPool.hpp"
#include <stdexcept>
void check(bool condition) { if (!condition) throw std::runtime_error("Test failed"); }
int main() {
    rpg::EventQueue events;
    rpg::Combat combat(events,42);
    rpg::Character a("a",{100,20,5}), b("b",{100,10,5});
    check(combat.hit(a,b)==15);
    check(combat.hit(a,b,0,1)==30);
    check(b.hp()==55 && events.drain().size()==2);
    rpg::Skill skill(std::make_unique<rpg::Recover>(),2);
    a.damage(50);
    check(skill.cast(combat,a,a) && a.hp()==75);
    check(!skill.cast(combat,a,a));
    skill.tick(2);
    check(skill.cast(combat,a,a) && a.hp()==100);
    rpg::MonsterAI ai;
    ai.tick(combat,b,a,20,0); check(ai.state()==rpg::State::Idle);
    ai.tick(combat,b,a,5,0); check(ai.state()==rpg::State::Chase);
    ai.tick(combat,b,a,1,0); check(ai.state()==rpg::State::Attack);
    auto hp=a.hp();
    ai.tick(combat,b,a,1,0.5); check(a.hp()==hp);
    b.damage(100); ai.tick(combat,b,a,1,1); check(ai.state()==rpg::State::Dead);
    check(combat.hit(b,a)==0 && b.heal(10)==0);
    rpg::Inventory inventory; inventory.add("potion",2);
    check(!inventory.remove("potion",3) && inventory.remove("potion",2) && inventory.count("potion")==0);
    rpg::ObjectPool<int,1> pool;
    auto h=pool.acquire(7); check(h.has_value() && *pool.get(*h)==7);
    check(!pool.acquire(8) && pool.release(*h) && !pool.release(*h));
    auto next=pool.acquire(9); check(next.has_value() && !pool.get(*h) && *pool.get(*next)==9);
}
