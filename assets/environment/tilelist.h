/**
 * @file tilelist.h
 * @author Radu Dimitrie Lecca
 * @brief File where the properties of the environment are defined
 * @version 1
 */
#ifndef TILELIST_H
#define TILELIST_H

#include "assets/entity/entity.h"
#include "assets/environment/tilenode.h"
#include <memory>
#include <vector>

using namespace std;
class Player;

/**
 * @brief The TileList class : A dynamic list of tile nodes, serving as a row in the game environment's tile grid
  */
class TileList
{
public:
    /**
     * @brief TileList : constructor for the tile list
     * @param b : a node to the environment's barriers
     * @param length : the length of the list
     */
    TileList( shared_ptr<Entity> b, int length);
    /**
     * @brief GetIndexForContent :
     * @param e
     * @return
     */
    int GetIndexForContent(Content e );
    /**
     * @brief BindBelow : function which takes a tilelist and links all of its tile nodes to be below this one. Used when generating the tilemap
     * @param t : the tile list to be linked
     */
    void BindBelow(TileList t);
    /**
     * @brief _list : The list of nodes on the row
     */
    vector<TileNode> _list;
    /**
     * @brief ~TileList : destructor
     */
    ~TileList();

private:
    /**
     * @brief _barrier : Node which, when pointed to, marks that the node is at the edge of the grid. Is a pointer whose address is in the environment class
     */
    shared_ptr<Entity> _barrier;


};

#endif // TILELIST_H
