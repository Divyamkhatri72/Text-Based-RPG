#include "tilelist.h"
#include <vector>

TileList::TileList(shared_ptr<Entity> b, int length)
{
    _barrier=b;
    for (int i=0;i<length;i++)
    {
        TileNode node;
        node.left  = _barrier;
        node.right = _barrier;
        node.up    = _barrier;
        node.down  = _barrier;
        node.content={-1,"empty"};

        if(!_list.empty()){
            _list.back().right = node.moveableSpace;
            node.left = _list.back().moveableSpace;
        }
        _list.push_back(node);
    }
}

/**
 * @brief TileList::GetIndexForEntity
 * @param e
 * @return
 */
int TileList::GetIndexForContent(Content e)
{
    /// for all entities in the list
    for(int i=0;i<static_cast<int>(_list.size());i++)
        /// if the list at this index is equal to 'e'
        if(_list[i].content.index==e.index)
            /// return said index
            return i;
    ///otherwise, return -1 as an iinvalid index value
    return -1;
}



void TileList::BindBelow(TileList t)
{
    if(t._list.size()==_list.size())
    {
        for (int i=0;i<static_cast<int>(_list.size());i++)
        {
            _list[i].down = t._list[i].moveableSpace;
            t._list[i].up=_list[i].moveableSpace;
        }
    }

}

TileList::~TileList()
{


}