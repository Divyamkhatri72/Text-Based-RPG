#include "player.h"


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

void Player::pickUp(Item newItem){
    int weight{armor.getWeight()+weapon.getWeight()+shield.getWeight()};

    if(!rings.empty())
        for (const Item &r : rings)
            weight+=r.getWeight();

    if(newItem.getWeight()+weight<=strength)
        switch (newItem.getCategory())
        {
        case ItemCategory::Armour:
            armor=newItem;
            break;
        case ItemCategory::Weapon:
            weapon=newItem;
            break;
        case ItemCategory::Shield:
            shield=newItem;
            break;
        case ItemCategory::Ring:
            rings.push_back(newItem);
            break;
        default:
            break;
        }

}




