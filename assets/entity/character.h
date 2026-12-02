#ifndef CHARACTER_H
#define CHARACTER_H

#include "entity.h"
#include "item.h"
#include <memory>
#include <vector>
#include <string>
#include <random>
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
    vector<Item> _inventory;
    float _AttackChance, _DefenceChance;


public:
    explicit Character(Race _race=Race::Human);
    int attack, defence, health, strength;
    float attackChance, defenceChance;

    void Interract() override;                        //overrides the onRemove function of the entity class
    void setRaceStats();
    void updateModifier();
    void refreshOrcStats();
    void attacking(Character& enemy);
    void defend(Character& enemy);
    void defeat(Player& player);
    void updateInventory(vector<Item>);
    void updateName(string name);
    Race getRace();
};

class Player : public Character{
public:
    Player(Race race=Race::Human, string name="");
    void SetDetails(Race race, string name);
    void Interract() override;
    void pickUp(Item& item);
    void victory(Character& enemy);
    void defeat();
    Race getRace(){ return this->_race;}
    int getACurrentAttack(){return attack;}
    float getAttackChance(){return attackChance;}
    int getCurrentDefence(){return defence;}
    float getDefenceChance(){return defenceChance;}
    int getCurrentHealth(){return health;}
    int getCurrentStrength(){return strength;}
    vector<Item> getInventory(){return _inventory;}
    int getGold(){return _gold;}
    string getName(){return _name;}


private:
    int _gold;
    string _name;
};

Character generateNPC();
#endif // CHARACTER_H