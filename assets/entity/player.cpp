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
    if(newItem.getWeight()+getRemainingCapacity()<=strength)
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

    updateModifier();
}

string Player::getRingNames()
{
    string rNames;
    for( Item &ring : rings)
    {
        rNames+=ring.getName();
        if(ring.getName()!=rings.back().getName())
            rNames+=", ";
            }
    return rNames;
}


int Player::getRemainingCapacity()
{
    int weight{armor.getWeight()+weapon.getWeight()+shield.getWeight()};

    if(!rings.empty())
        for (const Item &r : rings)
            weight+=r.getWeight();
    return weight;
}

void Player::addGold(int ammount)
{
    _gold+=ammount;
}
