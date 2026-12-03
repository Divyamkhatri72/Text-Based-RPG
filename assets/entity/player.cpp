/**
 * @file player.cpp
 * @author Divyam Khatri
 * @brief The file where the functions for the player character are defined
 * @version 1
 */

#include "player.h"

/**
 * @brief Player::Player
 * @param race
 * @param n
 */
Player::Player(Race race, string n): Character(race)
{
    _name=n;
    typeName= "character";
    _gold=0;
}

/**
 * @brief Player::SetDetails
 * @param race
 * @param name
 */
void Player::SetDetails(Race race, string name)
{
    _race=race;
    _name=name;
}

/**
 * @brief Player::victory
 * @param enemy
 */
void Player::victory(Character& enemy){
    int gold;
    gold = enemy.defence;
    this->_gold += gold;///< Add the gold to the player's sum of gold
}

/**
 * @brief Player::pickUp
 * @param newItem
 */
void Player::pickUp(Item newItem){
    ///if the weight of the new item is not higher than what they can carry at the moment
    if(newItem.getWeight()+getInventoryWeight()<=strength)
        ///Based on the new item's category
        switch (newItem.getCategory())
        {
            ///Assign it to one of the item slots
            case ItemCategory::Armour:
                armor=newItem;
                break;
            case ItemCategory::Weapon:
                weapon=newItem;
                break;
            case ItemCategory::Shield:
                shield=newItem;
                break;
            ///Or add to the list of rings if it is a ring
            case ItemCategory::Ring:
                rings.push_back(newItem);
                break;
            default:
                break;
        }
    updateModifier();///Update the player's stats
}

/**
 * @brief Player::getRingNames
 * @return
 */
string Player::getRingNames()
{
    string rNames;///< string value which will have all the names in order
    ///For each ring in the player's inventory
    for(int i=0;i<static_cast<int>(rings.size());i++)
    {
        rNames+=rings[i].getName();///< Add the name of a ring to the string
        ///If that ring isn't the last ring in the list
        if(i+1<static_cast<int>(rings.size()))
            rNames+=", ";///< Add a colon after the ring's name

    }
    return rNames;///< return the finished list
}

/**
 * @brief Player::getInventoryWeight
 * @return
 */
int Player::getInventoryWeight()
{

    int weight{armor.getWeight()+weapon.getWeight()+shield.getWeight()};///< add up all the weight of the sword, shield and armor

    ///If there are rings in the inventory
    if(!rings.empty())
        ///Take each ring...
        for (const Item &r : rings)
            weight+=r.getWeight();///< ...and add its weight as well
    return weight;///< return the total weight
}

void Player::addGold(int ammount)
{
    _gold+=ammount;
}
