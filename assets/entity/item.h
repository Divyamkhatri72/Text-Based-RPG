/**
 * @file item.h
 * @author Divyam Khatri
 * @brief The file where the properties of inventory items are defined
 * @version 1
 */

#ifndef ITEM_H
#define ITEM_H

#include "entity.h"
#include <string>
/**
 * @brief The ItemCategory enum: enum type for the category of item saved in the game. Used for where the item is to be stored in the inventory
 */
enum class ItemCategory{
    Weapon,
    Armour,
    Shield,
    Ring
};

/**
 * @brief The ItemType enum : enum type for identifying the item when the items' properties are set
 */
enum class ItemType{
    Sword,
    Dagger,
    PlateArmour,
    LeatherArmour,
    LargeShield,
    SmallShield,
    RingOfLife,
    RingOfStrength
};

/**
 * @brief The Item class : entities which can be equipped onto a character and modify its stats
 */
class Item : virtual public Entity{
private:

    /**
     * @brief _type : the item type of the item
     */
    ItemType _type;

    /**
     * @brief _category the item category of the item
     */
    ItemCategory _category;
    /**
     * @brief _name : string for the name of the project
     */
    std::string _name;
    /**
     * @brief _weight : the weight of the item. Used when checking the ability of the player to carry the item
     */
    int _weight{};

    /**
     * @brief _Attack, _Defence, _Health, _Strength : integer variables for the modfifers
     */
    int _Attack{}, _Defence{}, _Health{}, _Strength{};
public:
    Item();
    /**
     * @brief Item
     * @param type
     */
    Item(ItemType type);
    /**
     * @brief setItem : function which sets the item's stats. Used when initializing items on the board
     * @param type
     */
    void setItem(ItemType type);
    /**
     * @brief getType
     * @return the itemtype parameter used in the ga
     */
    ItemType getType() const { return _type; }
    /**
     * @brief getCategory : returns the category of item used
     * @return
     */
    ItemCategory getCategory() const { return _category; }
    /**
     * @brief getName : returns a
     * @return
     */
    const std::string& getName() const { return _name; }
    /**
     * @brief getAttackMod
     * @return the attack modifier
     */
    int getAttackMod() const { return _Attack; }
    /**
     * @brief getDefenceMod
     * @return the defence modifier
     */
    int getDefenceMod() const { return _Defence; }
    /**
     * @brief getHealthMod
     * @return the health modifier
     */
    int getHealthMod() const { return _Health; }
    /**
     * @brief getStrengthMod
     * @return the strength modifier
     */
    int getStrengthMod() const { return _Strength; }
    /**
     * @brief getWeight
     * @return the weight of the item
     */
    int getWeight() const { return _weight; }

};

#endif // ITEM_H