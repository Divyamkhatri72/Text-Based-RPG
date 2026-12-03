/**
 * @file character.h
 * @author Divyam Khatri
 * @brief The file where the properties of characters are defined
 * @version 1
 */
#ifndef CHARACTER_H
#define CHARACTER_H

#include "entity.h"
#include "item.h"
#include <vector>
#include <string>
#include <ctime>

using namespace std;

class Environment;
class Player;

/**
 * @brief The Race enum : enum used to determine the race of the character
 */
enum class Race{
    Human,
    Elf,
    Dwarf,
    Hobbit,
    Orc
};

/**
 * @brief The Character class : Child class of entity which is able to engage in combat, can store items as equipment and can be defeated
 */
class Character : virtual public Entity{
protected:
    /**
     * @brief _race : enum type for the character's race. Used when determining how the character is rendered on the field and what base stats the character has
     */
    Race _race;
    /**
     * @brief _name : string value for the character's name. Used for output commands during combat
     */
    string _name;
    /**
     * @brief _isDay : boolean value used to save periodically the day/night cycle from the environment
     */
    bool _isDay;
    /**
     * @brief weapon : the weapon the character wields
     */
    Item weapon;
    /**
     * @brief armor : the armor worn by the character
     */
    Item armor;
    /**
     * @brief shield ; the shield used by the character
     */
    Item shield;
    /**
     * @brief rings : the list of rings worn by the character
     */
    std::vector<Item> rings;
    /**
     * @brief isDefeated: boolean value that determines whether the character wasa defeated or not
     */
    bool isDefeated;
    /**
     * @brief _AttackChance : variables used to determine the chance a character will land their attack or succesfully defend from one
     */
    float _AttackChance, _DefenceChance;

public:
    /**
     * @brief Character : Constructor: creates a blank character
     * @param _race
     */
    explicit Character(Race _race=Race::Human);
    /**
     * @brief attack, defence, health, strength : parameters where the stats of the character are saved after applying the modifiers from the equipment
     */
    int attack, defence, health, strength;
    /**
     * @brief attackChance , defenceChance : variables used to determine the chance a character will land their attack or succesfully defend from one after modifiers are applied to them
     */
    float attackChance, defenceChance;
    /**
     * @brief generateNPC : function which randomly assigns the race and equipment of the character. Used by enemies when they are generated on the board
     */
    void generateNPC();
    /**
     * @brief setRaceStats: function which assigns the base stats of the character based on the race
     */
    void setRaceStats();
    /**
     * @brief updateModifier: function which updates the stats of the character based on the items they have in their inventory
     */
    void updateModifier();
    /**
     * @brief attacking : function which processes the attack a character does to another character
     * @param enemy : the target of the attack
     * @param output : pointer to the text output used in the game window to indicate the results of the player's actions
     */
    void attacking(Character& enemy, string& output);
    /**
     * @brief defend : function which processes the attempt a character does to defend from an enemy
     * @param enemy : the character who is responsible for the attack
     * @param output : pointer to the text output used in the game window to indicate the results of the player's actions
     */
    void defend(Character& enemy, string& output);
    /**
     * @brief updateName : function which changes the name of the character
     * @param name
     */
    void updateName(string name){ _name = name; };
    /**
     * @brief setDayTime : sets the time of day for the character
     * @param time
     */
    void setDayTime(bool time){ _isDay=time;};
    /**
     * @brief getRace
     * @return the race of the character
     */
    Race getRace(){ return _race; };
    /**
     * @brief IsDefeated
     * @return boolean value that determines whether an enemy was defeated or not
     */
    bool IsDefeated(){ return isDefeated; };

};

#endif // CHARACTER_H