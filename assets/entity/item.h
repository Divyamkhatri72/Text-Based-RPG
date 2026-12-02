#ifndef ITEM_H
#define ITEM_H

#include "entity.h"

#include <string>

enum class ItemCategory{
    Weapon,
    Armour,
    Shield,
    Ring
};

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

class Item : virtual public Entity{
private:
    ItemType _type;
    ItemCategory _category;
    std::string _name;
    int _weight{};

    // Changes applied to the owner's stats (negative = decrease)
    int _Attack{}, _Defence{}, _Health{}, _Strength{};
public:
    Item();
    Item(ItemType type);
    void setItem(ItemType type);

    ItemType getType() const { return _type; }
    ItemCategory getCategory() const { return _category; }
    const std::string& getName() const { return _name; }
    int getWeight() const { return _weight; }

    int getAttackMod() const { return _Attack; }
    int getDefenceMod() const { return _Defence; }
    int getHealthMod() const { return _Health; }
    int getStrengthMod() const { return _Strength; }
    int getweight() const { return _weight;}
};

#endif // ITEM_H