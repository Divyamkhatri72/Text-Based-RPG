/**
 * @file item.cpp
 * @author Divyam Khatri
 * @brief The file where the functions of an item are defined
 * @version 1
 */
#include "item.h"

/**
 * @brief Item::Item :constructor with no arguments. Sets the type of the item as a sword automatically, without changing the other values
 */
Item::Item() :_type(ItemType::Sword){}

/**
 * @brief Item::Item : constructor
 * @param type
 */
Item::Item(ItemType type)
{
    setItem(type);
}

/**
 * @brief Item::setItem
 * @param type
 */
void Item::setItem(ItemType type){

    typeName= "item";

    ///Based on the value of the itemtype, assign the appropriate values
    switch(type){
    case ItemType::Sword:
        _name = "Sword";
        _category = ItemCategory::Weapon;
        _weight = 10;
        _Attack = 10;
        break;

    case ItemType::Dagger:
        _name = "Dagger";
        _category = ItemCategory::Weapon;
        _weight = 5;
        _Attack = 5;
        break;

    case ItemType::PlateArmour:
        _name = "Plate Armour";
        _category = ItemCategory::Armour;
        _weight = 40;
        _Defence = 10;
        _Attack = -5;
        break;

    case ItemType::LeatherArmour:
        _name = "Leather Armour";
        _category = ItemCategory::Armour;
        _weight = 20;
        _Defence = 5;
        break;

    case ItemType::LargeShield:
        _name = "Large Shield";
        _category = ItemCategory::Shield;
        _weight = 30;
        _Defence = 10;
        _Attack = -5;
        break;

    case ItemType::SmallShield:
        _name = "Small Shield";
        _category = ItemCategory::Shield;
        _weight = 10;
        _Defence = 5;
        break;

    case ItemType::RingOfLife:
        _name = "Ring of Life";
        _category = ItemCategory::Ring;
        _weight = 1;
        _Health = 10;
        break;

    case ItemType::RingOfStrength:
        _name = "Ring of Strength";
        _category = ItemCategory::Ring;
        _weight = 1;
        _Strength = 50;
        _Health = -10;
        break;
    }
}

