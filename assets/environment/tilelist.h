#ifndef TILELIST_H
#define TILELIST_H

#include "assets/entity/entity.h"
#include "assets/environment/tilenode.h"
#include <memory>
#include <vector>

using namespace std;
class Player;

///structure of




/**
 * @brief The TileList class : A 'list' of tile nodes. Considerable as a row in the environment's grid.
  */
class TileList
{
public:
    TileList( shared_ptr<Entity> b, int length);

    int GetIndexForContent(shared_ptr<Entity> e );

    void BindBelow(TileList t);
    /**
     * @brief _list : The list of nodes on the row
     */
    vector<TileNode> _list;

    ~TileList();/// destructor . May use later to clean up the row

private:
    /**
     * @brief _barrier : Node which, when pointed to, marks that the node is at the edge of the grid. Is a pointer whose address is in the environment class
     */
    shared_ptr<Entity> _barrier;


};

#endif // TILELIST_H
