/**
 * @file character.cpp
 * @author Divyam Khatri
 * @brief The file where the functions for the characters are defined
 * @version 1
 */

#include "character.h"
#include <random>
#include <QKeyEvent>
#include "assets/environment/environment.h"
/**
 * @brief Character::Character
 * @param race
 */
Character::Character(Race race):_race(race)
{
    Environment e;
    _isDay = e.IsDayTime();
    setRaceStats();///< Set the stats of the character based on race
    updateModifier();///< Set stat modifiers based on equipment
    isDefeated=false;///< Set character as not defeated
}
/**
 * @brief Character::setRaceStats
 */
void Character::setRaceStats(){
    ///Based on the character's race, different base stats will be assigned to them
    switch(_race){
    case Race::Human:
        _Attack = 30;
        _AttackChance = 2.0f/3.0f;
        _Defence = 20;
        _DefenceChance = 1.0f/2.0f;
        _Health = 60;
        _Strength = 100;
        attack = _Attack;
        attackChance = _AttackChance;
        defence = _Defence;
        defenceChance = _DefenceChance;
        health = _Health;
        strength = _Strength;
        break;

    case Race::Elf:
        _Attack = 40;
        _AttackChance = 1.0f;
        _Defence = 10;
        _DefenceChance = 1.0f/4.0f;
        _Health = 40;
        _Strength = 70;
        attack = _Attack;
        attackChance = _AttackChance;
        defence = _Defence;
        defenceChance = _DefenceChance;
        health = _Health;
        strength = _Strength;
        break;

    case Race::Dwarf:
        _Attack = 30;
        _AttackChance = 2.0f/3.0f;
        _Defence = 20;
        _DefenceChance = 2.0f/3.0f;
        _Health = 50;
        _Strength = 130;
        attack = _Attack;
        attackChance = _AttackChance;
        defence = _Defence;
        defenceChance = _DefenceChance;
        health = _Health;
        strength = _Strength;
        break;

    case Race::Hobbit:
        _Attack = 25;
        _AttackChance = 1.0f/3.0f;
        _Defence = 20;
        _DefenceChance = 2.0f/3.0f;
        _Health = 70;
        _Strength = 85;
        attack = _Attack;
        attackChance = _AttackChance;
        defenceChance = _DefenceChance;
        defence = _Defence;
        health = _Health;
        strength = _Strength;
        break;

    case Race::Orc:
        if(_isDay){
            _Attack = 25;
            _AttackChance = 1.0f/4.0f;
            _Defence = 10;
            _DefenceChance = 1.0f/4.0f;

        }else{
            _Attack = 45;
            _AttackChance = 1.0f;
            _Defence = 25;
            _DefenceChance = 1.0f/2.0f;
        }
        _Health = 50;
        _Strength = 130;
        attack = _Attack;
        attackChance = _AttackChance;
        defence = _Defence;
        defenceChance = _DefenceChance;
        health = _Health;
        strength = _Strength;
        break;
    }
}
/**
 * @brief Character::updateModifier
 */
void Character::updateModifier(){
    setRaceStats();///<Refresh base stats

    ///Add all the bonuses of the sword, armor and shield on the equipping character
    attack = _Attack + weapon.getAttackMod()+armor.getAttackMod()+shield.getAttackMod();
    defence = _Defence+ weapon.getDefenceMod()+armor.getDefenceMod()+shield.getDefenceMod();
    health = _Health+ weapon.getHealthMod()+armor.getHealthMod()+shield.getHealthMod();
    strength = _Strength+ weapon.getStrengthMod()+armor.getStrengthMod()+shield.getStrengthMod();
    attackChance = _AttackChance;
    defenceChance = _DefenceChance;

    /// Go through each ring in the list and add their bonuses as well
    for(const Item &item : rings){
        attack   += item.getAttackMod();
        defence  += item.getDefenceMod();
        health   += item.getHealthMod();
        strength += item.getStrengthMod();
    }

    ///A ring shouldn't kill the character equiping it, so the statsare set in the chance this occurs
    if(health < 1) health = 1;
}
/**
 * @brief Character::refreshOrcStats
 */
void Character::refreshOrcStats(){

    Environment e;///< Environment reference
    ///If the player is not an orc, the function closes
    if(_race != Race::Orc) return;

    ///If it's daytime, set a specific set of stats
    if(e.IsDayTime()){
        _Attack = 25;  _AttackChance = 1.0f/4.0f;
        _Defence = 10; _DefenceChance = 1.0f/4.0f;
    }
    ///Or if it's night time, set a different set
    else {
        _Attack = 45;  _AttackChance = 1.0f;
        _Defence = 25; _DefenceChance = 1.0f/2.0f;
    }

    ///assign stats to the main function
    attack        = _Attack;
    defence       = _Defence;
    attackChance  = _AttackChance;
    defenceChance = _DefenceChance;
}

/**
 * @brief Character::defend
 * @param enemy
 * @param output
 */
void Character::defend(Character& enemy , string& output){

    mt19937 mt(time(0));///< mersenne twister. Used for random number generation
    int roll;///< Integer value where the value for each roll is assigned
    bool success;///< Boolean value which determines the success chance of the defence

    /// Roll a 1 out of 12 with the mt random number generator.
    /// It is 12 because that's the least common multiplier of 2,3 and 4, which are the denominator for the defence chance.
    /// As a result, this makes calculations easier
    roll = mt()%12;

    success = roll < 12*_DefenceChance;

    /// If the character succesfully defenced against the enemy
    if(success){
        output+=" only for "+ _name+" to parry the blow";
        /// Determine outcome based on the character's race
        switch(_race){
        ///Human / Dwarf -> no damage taken
        case Race::Human:
        case Race::Dwarf:
            output+=".\n No wound was present.\n";
            break;

        ///Elf -> heal by 1
        case Race::Elf:
            health++;
            output+=" and drain a smidget of vitality from the surrounding shrubbery.\n";
            break;

        ///Hobbit -> take a random ammount of damage between 0 to 6
        case Race::Hobbit:
            int reduced;
            reduced=mt()%6;
            health -= reduced;
            output+="enough to only lose "+to_string(reduced)+" points of health.\n";
            break;

        ///Orc -> behavior changes based on day
        case Race::Orc:
            int damage;
            ///If it's daytime
            if(_isDay)
            {
                ///Take a quarter of the dmg
                damage = enemy.attack - defence;
                damage /=4;
                health -= damage;
                output+="\n However, it was still strong enough to deal "+ to_string(damage)+" damage.\n";
            }
            ///Else
            else{
                ///heal by 1
                health++;
                output+=" and drain a smidget of vitality from the pitch black darkness.\n";
            }
            break;
        }
    }else{
        int damage;
        ///Calculate damage based on the characters' values after equipment bonuses are calculated
        damage = enemy.attack - defence;
        health -= damage;
        ///If the character has no health left
        if(health<=0)
        {
            isDefeated=true;///mark character as defeated
            output+="dealing "+ to_string(damage)+" damage.\n";
        }
        else
            output+="dealing "+ to_string(damage)+" damage.\n";
    }
}
/**
 * @brief Character::attacking
 * @param enemy
 * @param output
 */
void Character::attacking(Character& enemy,string& output){

    mt19937 mt(time(0));///< mersenne twister. Used for random number generation
    int roll{};///< Integer value where the value for each roll is assigned
    bool success;///< Boolean value which determines the success chance of the attack

    /// If the character is an orc
    if(_race == Race::Orc){
        refreshOrcStats();///< Refresh the character's stats
    }

    ///If the enemy is an orc
    if(enemy._race == Race::Orc){
        enemy.refreshOrcStats();///< Refresh the enemy orc's stats
    }

    /// Roll a 1 out of 12 with the mt random number generator.
    /// It is 12 because that's the least common multiplier of 2,3 and 4, which are the denominators for the attack chance.
    /// As a result, this makes calculations easier
    roll = mt()%12;
    success = roll < 12*attackChance;

    ///If the enemy is the player character
    if(enemy._name=="You")
        enemy._name="you";///< capitalize the name

    ///If the player successfully hits the enemy
    if(success){
        output+=_name+" struck "+enemy._name+", ";
        enemy.defend(*this, output);///< have the enemy try to defend themselves
    }
    ///Else
    else
        output+=_name+" whiffed the attack.\n";///< Notify that the character failed their attack
}

/**
 * @brief Character::generateNPC
 */
void Character::generateNPC(){
    Environment e;

    random_device r;///< Initialize random device
    mt19937 mt(r());///< Initialize a mersenne twister and have the random device generate a seed for it

    int nameRoll{0};///< Initialize name roll
    int raceRoll{0};///< Initialize race roll
    nameRoll = mt()%10;///< Roll a random number between 0 and 9

    vector<string> nameList{"Behelet", "Marrawan", "Mordred", "Kallagan", "Phobos", "Silvan", "Alamaaar", "Gkruwne", "Eme", "Princess"}; ///< Initialize the list of name options
    raceRoll = mt()%5; ///< Roll a random number between 0 and 4
    _race=static_cast<Race>(raceRoll);///< Convert the randomly generated number into the character's race
    _name=nameList[nameRoll];///< Use nameroll as an index for the list of name options. Pick the name at that index as the name of the character

    int typeRoll = mt() % 3;///< Initialize type roll as a random number between 0 and 2
    ///If it's less than 2
    if(typeRoll<2)
        weapon.setItem(static_cast<ItemType>(typeRoll));///< the character will be equipped with one of the 2 weapons in the game

    typeRoll = mt() % 3;///< reroll type roll
    ///If it's less than 2
    if(typeRoll<2)
        armor.setItem(static_cast<ItemType>(typeRoll+2));///< the character will be equipped with one of the 2 armor types in the game

    typeRoll = mt() % 3;///< reroll type roll
    ///If it's less than 2
    if(typeRoll<2)
        shield.setItem(static_cast<ItemType>(typeRoll+4));///< the character will be equipped with one of the 2 shields in the game

    typeRoll = mt() % 3;///< reroll type roll

    int typeRingRoll{};///< Initialize type ring roll
    ///If type roll is larger than 0
    if(typeRoll>0)
        ///For every number less than typeroll
        for( int i=0;i<=typeRoll;i++)
        {
            typeRingRoll = mt() % 2;///< assign type ring roll to be either 0 and 1
            Item it{static_cast<ItemType>(typeRingRoll+6)};///< use the typeroll to create one of the 2 rings in the game
            rings.push_back(it);///< the character will be equipped with the ring
        }
}

