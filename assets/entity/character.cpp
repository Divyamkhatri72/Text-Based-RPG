#include "character.h"
#include <random>
#include <QKeyEvent>
#include "assets/environment/environment.h"

Character::Character(Race race)
{
    Environment e;
    _isDay = e.IsDayTime();
    _race=race;

    setRaceStats();
    updateModifier();
}

void Character::setRaceStats(){
    switch(_race){
    case Race::Human:
        _Attack = 30;
        _AttackChance = 2.0f/3.0f;
        _Defence = 20;
        _DefenceChance = 1.0f/2.0f;
        _Health = 60;
        _Strength = 100;
        attack = _Attack;
        attackChance = _AttackChance;
        defence = _Defence;
        defenceChance = _DefenceChance;
        health = _Health;
        strength = _Strength;
        break;

    case Race::Elf:
        _Attack = 40;
        _AttackChance = 1.0f;
        _Defence = 10;
        _DefenceChance = 1.0f/4.0f;
        _Health = 40;
        _Strength = 70;
        attack = _Attack;
        attackChance = _AttackChance;
        defence = _Defence;
        defenceChance = _DefenceChance;
        health = _Health;
        strength = _Strength;
        break;

    case Race::Dwarf:
        _Attack = 30;
        _AttackChance = 2.0f/3.0f;
        _Defence = 20;
        _DefenceChance = 2.0f/3.0f;
        _Health = 50;
        _Strength = 130;
        attack = _Attack;
        attackChance = _AttackChance;
        defence = _Defence;
        defenceChance = _DefenceChance;
        health = _Health;
        strength = _Strength;
        break;

    case Race::Hobbit:
        _Attack = 25;
        _AttackChance = 1.0f/3.0f;
        _Defence = 20;
        _DefenceChance = 2.0f/3.0f;
        _Health = 70;
        _Strength = 85;
        attack = _Attack;
        attackChance = _AttackChance;
        defenceChance = _DefenceChance;
        defence = _Defence;
        health = _Health;
        strength = _Strength;
        break;

    case Race::Orc:
        if(_isDay){
            _Attack = 25;
            _AttackChance = 1.0f/4.0f;
            _Defence = 10;
            _DefenceChance = 1.0f/4.0f;

        }else{
            _Attack = 45;
            _AttackChance = 1.0f;
            _Defence = 25;
            _DefenceChance = 1.0f/2.0f;
        }
        _Health = 50;
        _Strength = 130;
        attack = _Attack;
        attackChance = _AttackChance;
        defence = _Defence;
        defenceChance = _DefenceChance;
        health = _Health;
        strength = _Strength;
        break;
    }
}

void Character::updateModifier(){
    setRaceStats();

    attack = _Attack;
    defence = _Defence;
    health = _Health;
    strength = _Strength;
    attackChance = _AttackChance;
    defenceChance = _DefenceChance;

    for(const Item& item : _inventory){
        attack   += item.getAttackMod();
        defence  += item.getDefenceMod();
        health   += item.getHealthMod();
        strength += item.getStrengthMod();
    }

    if(health < 1) health = 1;   //Note: a ring shouldn't kill the character
}

void Character::refreshOrcStats(){
    Environment e;
    if(_race != Race::Orc) return;

    if(e.IsDayTime()){
        _Attack = 25;  _AttackChance = 1.0f/4.0f;
        _Defence = 10; _DefenceChance = 1.0f/4.0f;
    } else {
        _Attack = 45;  _AttackChance = 1.0f;
        _Defence = 25; _DefenceChance = 1.0f/2.0f;
    }
    attack        = _Attack;
    defence       = _Defence;
    attackChance  = _AttackChance;
    defenceChance = _DefenceChance;
}

void Character::defend(Character& enemy){
    mt19937 mt(time(0));
    int roll;
    bool success;

    roll = mt()%12;    //it is 12 because that's the lcm of 2,3 and 4 which are the denominator for defence chance making calculations easier

    success = roll < 12*_DefenceChance;

    if(success){
        switch(_race){
        case Race::Human:
            break;

        case Race::Elf:
            health++;
            break;

        case Race::Dwarf:
            break;

        case Race::Hobbit:
            health -= mt()%6;
            break;

        case Race::Orc:
            int damage;
            if(_isDay){
                damage = enemy.attack - defence;
                damage /=4;
                health -= damage;
            }else{
                health++;
            }
            break;

        }
    }else{
        int damage;
        damage = enemy.attack - defence;            //note that attack and defence are calculated by taking items into account
        health -= damage;
    }

}

void Character::attacking(Character& enemy){
    mt19937 mt(time(0));
    int roll{};
    bool success;

    if(_race == Race::Orc){
        refreshOrcStats();
    }

    if(enemy._race == Race::Orc){
        enemy.refreshOrcStats();
    }


    roll = mt()%12;
    success = roll < 12*attackChance;

    if(success){
        enemy.defend(*this);
    }
}

void Character::defeat(Player& player){
    player.victory(*this);

}

Race Character::getRace(){
    return this->_race;
}

void Character::Interract(){

}

void Character::updateInventory(vector<Item> stuff){
    _inventory = stuff;
}

void Character::updateName(string name){
    _name = name;
}

Player::Player(Race race, string n): Character(race)
{
    _name=n;
    typeName= "character";
}

void Player::SetDetails(Race race, string name)
{
    _race=race;
    _name=name;
}

void Player::victory(Character& enemy){
    int gold;
    gold = enemy.defence;
    this->_gold += gold;

}

void Player::pickUp(Item& item){
    this->_inventory.push_back(item);
    updateModifier();
    int itemWeight{};
    int totalWeight{};
    int allowedWeight = this->getCurrentStrength();

    for(int i =0; i < static_cast<int>(_inventory.size()); i++){
        itemWeight = item.getWeight();
        totalWeight += itemWeight;

        if(totalWeight > allowedWeight || item.getType() == _inventory[i].getType()){
            _inventory.pop_back();
            updateModifier();
            break;
        }

    }

}

void Player::Interract(){

}

void Player::defeat(){

}

Character generateNPC(){
    Environment e;

    int itemRoll{};
    int nameRoll{};
    int raceRoll{};
    vector<string> nameList;
    string name;
    vector<Item> inventory;

    mt19937 mt(time(nullptr));
    nameList = {"Aldric", "Thalindra", "Vaelorn", "Eryndor", "Morgath", "Sylvara", "Kaelith", "Draven", "Nymeria", "Zephros"};
    itemRoll = mt()%3;               ///NPC can have atmost 2 items;
    nameRoll = mt()%10;
    raceRoll = mt()%5;

    name = nameList[nameRoll];
    Race race = static_cast<Race>(raceRoll);

    for (int i = 0; i < itemRoll; i++)
    {
        int typeRoll = mt() % 8;

        ItemType type = static_cast<ItemType>(typeRoll);

        Item item(type);

        inventory.push_back(item);
    }

    Character npc(race);
    npc.updateName(name);
    npc.updateInventory(inventory);
    return npc;
}

