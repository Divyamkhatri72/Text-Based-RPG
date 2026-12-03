#include "character.h"
#include <random>
#include <QKeyEvent>
#include "assets/environment/environment.h"

Character::Character(Race race):_race(race)
{
    Environment e;
    _isDay = e.IsDayTime();
    setRaceStats();
    updateModifier();
}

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

void Character::updateModifier(){
    setRaceStats();

    attack = _Attack + weapon.getAttackMod()+armor.getAttackMod()+shield.getAttackMod();
    defence = _Defence+ weapon.getDefenceMod()+armor.getDefenceMod()+shield.getDefenceMod();
    health = _Health+ weapon.getHealthMod()+armor.getHealthMod()+shield.getHealthMod();
    strength = _Strength+ weapon.getStrengthMod()+armor.getStrengthMod()+shield.getStrengthMod();
    attackChance = _AttackChance;
    defenceChance = _DefenceChance;

    for(const Item &item : rings){
        attack   += item.getAttackMod();
        defence  += item.getDefenceMod();
        health   += item.getHealthMod();
        strength += item.getStrengthMod();
    }

    if(health < 1) health = 1;   //Note: a ring shouldn't kill the character
}

void Character::refreshOrcStats(){
    Environment e;
    if(_race != Race::Orc) return;

    if(e.IsDayTime()){
        _Attack = 25;  _AttackChance = 1.0f/4.0f;
        _Defence = 10; _DefenceChance = 1.0f/4.0f;
    } else {
        _Attack = 45;  _AttackChance = 1.0f;
        _Defence = 25; _DefenceChance = 1.0f/2.0f;
    }
    attack        = _Attack;
    defence       = _Defence;
    attackChance  = _AttackChance;
    defenceChance = _DefenceChance;
}

void Character::defend(Character& enemy , string& output){
    mt19937 mt(time(0));
    int roll;
    bool success;

    roll = mt()%12;    //it is 12 because that's the lcm of 2,3 and 4 which are the denominator for defence chance making calculations easier

    success = roll < 12*_DefenceChance;

    if(success){
        output+=" only for "+ _name+" to parry the blow.\n";
        switch(_race){
        case Race::Human:
            output+=" They are unscathed.\n\n";
            break;

        case Race::Elf:
            health++;
            output+="At the point they were struck, "+_name+" drained a smidget of their foe's vitality.\n\n";
            break;

        case Race::Dwarf:
            output+=" They are unscathed.\n\n";
            break;

        case Race::Hobbit:
            int reduced;
            reduced=mt()%6;
            health -= reduced;
            output+="They only lost "+to_string(reduced)+" points of health!\n\n";
            break;

        case Race::Orc:
            int damage;
            if(_isDay){
                damage = enemy.attack - defence;
                damage /=4;
                health -= damage;
                output+="Although, "+_name+" was too feeble to tank the hit, losing "+ to_string(damage)+" health in the process.\n\n";
            }else{
                health++;
                output+="At the point they were struck, "+_name+" drained a smidget of their foe's vitality.\n\n";
            }
            break;

        }
    }else{
        int damage;
        damage = enemy.attack - defence;            //note that attack and defence are calculated by taking items into account
        health -= damage;
        output+="dealing "+ to_string(damage)+" damage to "+_name+" .\n\n";
    }

}

void Character::attacking(Character& enemy,string& output){
    mt19937 mt(time(0));
    int roll{};
    bool success;

    if(_race == Race::Orc){
        refreshOrcStats();
    }

    if(enemy._race == Race::Orc){
        enemy.refreshOrcStats();
    }


    roll = mt()%12;
    success = roll < 12*attackChance;

    if(success){
        output+=_name+" proceeds to strike "+enemy._name+", ";
        enemy.defend(*this, output);
    }
    else
        output+=_name+" whiffed their attack.\n\n";
}

Race Character::getRace(){
    return this->_race;
}
void Character::updateName(string name){
    _name = name;
}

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

