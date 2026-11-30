#ifndef ENTITY_H
#define ENTITY_H

class Entity{
    protected:
        int positionX, positionY;

    public:
        Entity();
        virtual void onRemove();
        int getX() const { return positionX; };
        int getY() const { return positionY; };
        void setPosition(int x, int y){ positionX= x; positionY = y;}
        virtual ~Entity();
};

#endif // ENTITY_H
