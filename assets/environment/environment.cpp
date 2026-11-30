/**
 * @file environment.cpp
 * @author Radu Dimitrie Lecca
 * @brief ...
 * @version 0
 * @date
 */
#include "assets/environment/environment.h"
#include "assets/environment/tilelist.h"
#include "qobject.h"
#include <random>

/**
 * @brief Environment::Environment : Constructor for the environment
 * @param p
 */
Environment::Environment():
     _rng(random_device{}()), _nrOfMoves(0),
    _isDaytime(true)
{

}
/**
 * @brief Environment::ReceiveCommand
 * @param c : command
 */
void Environment::ReceiveCommand(QChar c)
{
    /// Count that a move was made pre-amptively
    _nrOfMoves++;
    switch(c.toLatin1()){
    case 'N':
        /// if the node above the player's current one doesn't point to an enemy, item or a barrier
        ///     make that one point to the player instead
        ///     make the node that previously pointed to the player point to the _empty entity instead
        break;
    case 'E':
        /// if the node to the right of the player's current one doesn't point to an enemy, item or a barrier
        ///     make that one point to the player instead
        ///     make the node that previously pointed to the player point to the _empty entity instead
        ///
        break;
    case 'W':
        /// if the node to the left of the player's current one doesn't point to an enemy, item or a barrier
        ///     make that one point to the player instead
        ///     make the node that previously pointed to the player point to the _empty entity instead
        break;
    case 'S':
        /// if the node above the player's current one doesn't point to an enemy, item or a barrier
        ///     make that one point to the player instead
        ///     make the node that previously pointed to the player point to the _empty entity instead
        break;
    case 'p':
        /// if any node around the player's current one points to an item
        ///     add the item to the player's inventory
        ///     remove item off the board
        break;
    case 'a':
        /// if any node around the player's current points to an enemy
        ///     attack enemy
        break;
    case 'l':
        //shows board, or at least some of it
        break;
    case 'i':
        //shows inventory
        break;
    case 'e':
        //exit the game
        return;
        break;
    default:
        /// Command is not recognised, therefore it is no longer counted as a valid move
        _nrOfMoves--;
        break;
    }
    ///> If 5 command were succesfully executed, the time is switched from day to night or vice-versa
    if(_nrOfMoves>=5)
    {
        _isDaytime=_isDaytime?false:true;
        _nrOfMoves=0;
    }
}

/**
 * @brief Environment::setGridSize
 * @param x : width
 * @param y : height
 */

void Environment::generateMap(int length, int width)
{
    _gameGrid.clear();
    _enemies.clear();

    _x=length;
    _y=width;

    // length = tiles per row (columns), width = number of rows
    for(int row = 0; row < width; row++){
        TileList list(make_shared<Entity>(_barrier),width);

        for(int col = 0; col < length; col++){
            int roll = _rng() % 10;
            shared_ptr<Entity> content;

            if(roll < 4){
                content = nullptr;   // 0-3: empty (40%)
            }
            else if(roll < 7){       // 4-6: enemy (30%)
                Race race = static_cast<Race>(_rng() % 5);
                Character enemy =*new Character(race,make_shared<bool>(_isDaytime));
                _enemies.push_back(enemy);
                content = make_shared<Entity>(_enemies.back());
            }
            else{                    // 7-9: item (30%)
                ItemType type = static_cast<ItemType>(_rng() % 8);
                Item item{type};
                _items.push_back(item);
                content = make_shared<Entity>(_items.back());
            }
            list._list[col].content=content;

        }
        if(_gameGrid.size()>0)
            _gameGrid.back().BindBelow(list);
        _gameGrid.push_back(list);
    }

    // Link each row to the one below it
    for(int row = 0; row + 1 < width; row++){
   //     _gameGrid[row].BindBelow(_gameGrid[row + 1]);
    }
}

/**
 * @brief Environment::PlacePlayer : Assigns a player to the environment. Needs name change
 * @param p
 */
void Environment::PlacePlayer(shared_ptr<Player> p)
{
    _player=p;
}

/**
 * @brief Environment::getTileEntity
 * @param x
 * @param y
 * @return the shared pointer to the entity at those coordinates
 */
shared_ptr<Entity> Environment::getTileEntity( int x, int y)
{
    if((x<_x && x>0) && (y<_y && y>0))
    {
        return _gameGrid[x]._list[y].content;
    }
    else
        return nullptr;
}
/**
 * @brief Environment::Width : returns the current width of the environment's grid
 * @return integer value
 */
int Environment::Width(){
    return _x;
}

/**
 * @brief Environment::Height : returns the current height of the environment's grid
 * @return integer value
 */
int Environment::Height(){
    return _y;
}
