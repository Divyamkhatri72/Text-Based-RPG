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
    setRaceStats();
    updateModifier();
    isDefeated=false;
}
/**
 * @brief Character::setRaceStats
 */
void Character::setRaceStats(){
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

    setRaceStats();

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
        output+=_name+" whiffed their attack.\n";///< Notify that the character failed their attack
}

/**
 * @brief Character::generateNPC
 */
void Character::generateNPC(){
    Environment e;

    random_device r;
    mt19937 mt(r());

    int nameRoll{0};
    int raceRoll{0};
    nameRoll = mt()%10;

    vector<string> nameList{"Behelet", "Marrawan", "Mordred", "Kallagan", "Phobos", "Silvan", "Alamaaar", "Gkruwne", "Eme", "Princess"};
raceRoll = mt()%5;
    _race=static_cast<Race>(raceRoll);
    _name=nameList[nameRoll];

    int typeRoll = mt() % 3;
    if(typeRoll<2)
        weapon.setItem(static_cast<ItemType>(typeRoll));

    typeRoll = mt() % 3;
    if(typeRoll<2)
        armor.setItem(static_cast<ItemType>(typeRoll+2));

    typeRoll = mt() % 3;
    if(typeRoll<2)
        shield.setItem(static_cast<ItemType>(typeRoll+4));

    typeRoll = mt() % 2;

    if(typeRoll<2)
        for( int i=0;i<=typeRoll;i++)
        {
            typeRoll = mt() % 2;
            Item it{static_cast<ItemType>(typeRoll+6)};

        }
}

