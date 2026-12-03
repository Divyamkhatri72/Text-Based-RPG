#ifndef PLAYER_H
#define PLAYER_H

#include "assets/entity/character.h"


class Player : public Character{
public:
    Player(Race race=Race::Human, string name="");
    void SetDetails(Race race, string name);
    void pickUp(Item item);
    void victory(Character& enemy);
    Race getRace(){ return this->_race;}
    int getACurrentAttack(){return attack;}
    float getAttackChance(){return attackChance;}
    int getCurrentDefence(){return defence;}
    float getDefenceChance(){return defenceChance;}
    int getCurrentHealth(){return health;}
    int getCurrentStrength(){return strength;}


    string getWeaponName(){return weapon.getName();};
    string getArmorName(){return armor.getName();};
    string getShieldName(){return shield.getName();};
    string getRingNames();
    int getRemainingCapacity();

    int getGold(){return _gold;}
    void addGold(int ammount);
    string getName(){return _name;}

private:
    int _gold;
};

#endif // PLAYER_H
