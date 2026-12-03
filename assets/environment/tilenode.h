/**
 * @file tilenode.h
 * @author Radu Dimitrie Lecca
 * @brief Fle where the properties of the environment are defined
 * @version 1
 */

#ifndef TILENODE_H
#define TILENODE_H


/**
 * @brief The TileNode class: Nodes for the list, serving as tiles on the board and arranged in a grid-like pattern.
 * A tile node has an address to the entity that is "located on that tile" and addresses for the entities "located" to the left,right,in front of and behind the entity.
 */

#include "assets/entity/entity.h"
#include <memory>
using namespace std;

struct Content{
    int index;
    string contentType;

};

struct TileNode {
    shared_ptr<Entity> moveableSpace;
    Content content;
    shared_ptr<Entity> left;
    shared_ptr<Entity> right;
    shared_ptr<Entity> up;
    shared_ptr<Entity> down;
};


#endif // TILENODE_H
