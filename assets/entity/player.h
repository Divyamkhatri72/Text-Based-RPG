/**
 * @file player.h
 * @author Divyam Khatri
 * @brief The file where the properties of the character controlled by the player are defined
 * @version 1
 */
#ifndef PLAYER_H
#define PLAYER_H

#include "assets/entity/character.h"

/**
 * @brief The Player class : child of the character class that has the properties needed to act as an avatar for the user
 */
class Player : public Character{
public:
    /**
     * @brief Player : constructor
     * @param race
     * @param name
     */
    Player(Race race=Race::Human, string name="");
    /**
     * @brief SetDetails : function used to set the player's details after the player inputs their details in the character select screen.
     * @param race
     * @param name
     */
    void SetDetails(Race race, string name);\
    /**
     * @brief pickUp : function which adds an item to the inventory
     * @param item
     */
    void pickUp(Item item);

    void victory(Character& enemy);
    /**
     * @brief getRace
     * @return the player's race
     */
    Race getRace(){ return this->_race;}
    /**
     * @brief getACurrentAttack
     * @return the player's attack
     */
    int getACurrentAttack(){return attack;}
    /**
     * @brief getAttackChance
     * @return the player's current attack chance after equipment buffs
     */
    float getAttackChance(){return attackChance;}
    /**
     * @brief getCurrentDefence
     * @return the player's current defence after equipment buffs
     */
    int getCurrentDefence(){return defence;}
    /**
     * @brief getDefenceChance
     * @return the player's current defence chance after equipment buffs
     */
    float getDefenceChance(){return defenceChance;}
    /**
     * @brief getCurrentHealth
     * @return the player's current health after equipment buffs
     */
    int getCurrentHealth(){return health;}
    /**
     * @brief getCurrentStrength
     * @return the player's strength after equipment buffs
     */
    int getCurrentStrength(){return strength;}
    /**
     * @brief getWeaponName
     * @return the name of the player's weapon
     */
    string getWeaponName(){return weapon.getName();};
    /**
     * @brief getArmorName
     * @return the name of the player's armor
     */
    string getArmorName(){return armor.getName();};
    /**
     * @brief getShieldName
     * @return the name ofthe player's shield
     */
    string getShieldName(){return shield.getName();};
    /**
     * @brief getRingNames
     * @return a list of all the rings equipped by the player
     */
    string getRingNames();
    /**
     * @brief getInventoryWeight
     * @return the weight of all the items equipped by the player
     */
    int getInventoryWeight();
    /**
     * @brief getGold
     * @return the gold the player accumulated
     */
    int getGold(){return _gold;}
    /**
     * @brief addGold : Function which adds a certain ammount of gold to the player
     * @param ammount
     */
    void addGold(int ammount);
    /**
     * @brief getName
     * @return the player's name
     */
    string getName(){return _name;}

private:
    /**
     * @brief _gold : integer value for the gold accumulated after each battle
     */
    int _gold;
};

#endif // PLAYER_H
