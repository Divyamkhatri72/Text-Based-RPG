#ifndef CHARACTER_H
#define CHARACTER_H

#include "entity.h"
#include "item.h"
#include <memory>
#include <vector>
#include <string>
#include <ctime>

using namespace std;

class Environment;
class Player;

enum class Race{
    Human,
    Elf,
    Dwarf,
    Hobbit,
    Orc
};

class Character : virtual public Entity{
protected:
    Race _race;
    string _name;
    bool _isDay;
    Item weapon;
    Item armor;
    Item shield;
    bool isDefeated;
    std::vector<Item> rings;

    float _AttackChance, _DefenceChance;


public:
    explicit Character(Race _race=Race::Human);
    int attack, defence, health, strength;
    float attackChance, defenceChance;
    void generateNPC();                       //overrides the onRemove function of the entity class
    void setRaceStats();
    void updateModifier();
    void refreshOrcStats();
    void attacking(Character& enemy, string& output);
    void defend(Character& enemy, string& output);
    void updateName(string name);
    Race getRace();
    bool IsDefeated(){return isDefeated;};
};

#endif // CHARACTER_H