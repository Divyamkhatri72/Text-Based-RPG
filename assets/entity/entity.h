#ifndef ENTITY_H
#define ENTITY_H
#include <string>

class Entity{
    protected:
        int positionX, positionY, subType;
        int _Attack{}, _Defence{}, _Health{}, _Strength{};
        std::string typeName;


    public:
        Entity();
        virtual void Interract();
        std::string getItemType() const {return typeName;};
        int getItemSubtype() const {return subType;};
        int getAttack(){return _Attack;}
        int getHealth(){return _Health;}
        int getStrength(){return _Strength;}
        int getDefence(){return _Defence;}

        int getX() const { return positionX; };
        int getY() const { return positionY; };
        void setPosition(int x, int y){ positionX= x; positionY = y;}
        virtual ~Entity();
};

#endif // ENTITY_H
