#include "player.h"


Player::Player(Race race, string n): Character(race)
{
    _name=n;
    typeName= "character";
    _gold=0;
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
    if(newItem.getWeight()+getInventoryWeight()<=strength)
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
    for(int i=0;i<static_cast<int>(rings.size());i++)
    {
        rNames+=rings[i].getName();
        if(i+1<static_cast<int>(rings.size()))
            rNames+=", ";

    }
    return rNames;
}


int Player::getInventoryWeight()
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
