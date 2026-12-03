/**
 * @file tilelist.cpp
 * @author Radu Dimitrie Lecca
 * @brief The file where the functions of the tile nodes are defiend
 * @version 1
 */
#include "tilelist.h"
#include <vector>

/**
 * @brief TileList::TileList : constructor
 * @param b : entity used as barrier
 * @param length : the length of the dynamic list
 */
TileList::TileList(shared_ptr<Entity> b, int length)
{
    _barrier=b;///< Set b as the barrier reference
    ///Iterate length ammount of times
    for (int i=0;i<length;i++)
    {
        TileNode node;///< make new tile node
        /// Only link to the referrence to the barrier at the start
        node.left  = _barrier;
        node.right = _barrier;
        node.up    = _barrier;
        node.down  = _barrier;
        node.content={-1,"empty"};///< keep the content of the items empty

        ///If there are more items in the list thatwere added before the new node
        if(!_list.empty()){
            ///link the new node to the previous last one
            _list.back().right = node.moveableSpace;
            node.left = _list.back().moveableSpace;
        }
        ///add the finished node to the list
        _list.push_back(node);
    }
}

/**
 * @brief TileList::GetIndexForEntity
 * @param e
 * @return integer value
 */
int TileList::GetIndexForContent(Content e)
{
    /// for all content refferences in the list
    for(int i=0;i<static_cast<int>(_list.size());i++)
        /// if the list at this index has the same index as e
        if(_list[i].content.index==e.index)
            /// return the content's index in the dybamic list
            return i;
    ///otherwise, return -1 as an iinvalid index value
    return -1;
}


/**
 * @brief TileList::BindBelow
 * @param t
 */
void TileList::BindBelow(TileList t)
{
    ///If the tileList t is as long as this one
    if(t._list.size()==_list.size())
    {
        /// for every item in both lists
        for (int i=0;i<static_cast<int>(_list.size());i++)
        {
            ///link the items in t below the ones in this one
            _list[i].down = t._list[i].moveableSpace;
            t._list[i].up=_list[i].moveableSpace;
        }
    }

}

TileList::~TileList()
{


}