/**
 * @file entity.h
 * @author Divyam Khatri
 * @brief The file where the properties of the parent clas for interractable items are defined
 * @version 1
 */
#ifndef ENTITY_H
#define ENTITY_H
#include <string>

/**
 * @brief The Entity class : virtual parent class used to set up the properties of interractable objects in the game
 */
class Entity{
protected:
    /**
     * @brief positionX,positionY,subType : values for referencing the player's X and Y coordinates on the board, alongside the sub-type of the item
     */
    int positionX, positionY, subType;
    /**
     * @brief _Attack,_Defence,_Health,_Strength : integer variables for combat stats
     */
    int _Attack{}, _Defence{}, _Health{}, _Strength{};
    /**
     * @brief typeName : the name of the type of item used
     */
    std::string typeName;


public:
    /**
     * @brief Entity : constructor
     */
    Entity();
    /**
     * @brief getItemType
     * @return the type of entity used
     */
    std::string getItemType() const {return typeName;};
    int getItemSubtype() const {return subType;};
    /**
     * @brief getAttack
     * @return the entity's attack parameter
     */
    int getAttack(){return _Attack;}
    /**
     * @brief getHealth
     * @return  the entity's health parameter
     */
    int getHealth(){return _Health;}
    /**
     * @brief getStrength
     * @return  the entity's strength parameter
     */
    int getStrength(){return _Strength;}
    /**
     * @brief getDefence
     * @return  the entity's defence parameter
     */
    int getDefence(){return _Defence;}

    /**
     * @brief getX
     * @return the entity's X parameter
     */
    int getX() const { return positionX; };
    /**
     * @brief getY
     * @return the entity's Y parameter
     */
    int getY() const { return positionY; };
    /**
     * @brief setPosition : function which sets up the x and y parameters
     * @param x
     * @param y
     */
    void setPosition(int x, int y){ positionX= x; positionY = y;}
    virtual ~Entity();
};

#endif // ENTITY_H
