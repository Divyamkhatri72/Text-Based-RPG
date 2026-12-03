/**
 * @file tilenode.h
 * @author Radu Dimitrie Lecca
 * @brief File where the properties of the environment are defined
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

/**
 * @brief The Content class : struct class which contains a reference to an entity in the inventory
 */
struct Content{
    /**
     * @brief index : the index in the vector in which the entity's data is stored
     */
    int index;
    /**
     * @brief contentType : the type of entity
     */
    string contentType;

};
/**
 * @brief The TileNode class : node for a dynamic node grid.
 */
struct TileNode {
    /**
     * @brief moveableSpace : space in which the player character can be moved inro
     */
    shared_ptr<Entity> moveableSpace;
    /**
     * @brief content : content that references what entity is positioned on this tile
     */
    Content content;
    /**
     * @brief left, right, up, down : pointers to the neighbouring nodes in the grid
     */
    shared_ptr<Entity> left;
    shared_ptr<Entity> right;
    shared_ptr<Entity> up;
    shared_ptr<Entity> down;
};


#endif // TILENODE_H
