/**
 * @file environment.cpp
 * @author Radu Dimitrie Lecca
 * @brief ...
 * @version 0
 * @date
 */
#include "assets/environment/environment.h"
#include "assets/environment/tilelist.h"
#include "qdebug.h"
#include "qobject.h"
#include <random>
#include <iostream>



using namespace std;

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
        movePlayer(-1,0);
        break;

    case 'E':
        movePlayer(0,1);
        break;

    case 'W':
        movePlayer(0,-1);
        break;

    case 'S':
        movePlayer(1,0);
        break;

    case 'p': {
        auto& content = _gameGrid[_player->getY()]._list[_player->getX()].content;
        auto item = dynamic_pointer_cast<Item>(content);

        if(!item){
            cout << "Nothing to pick up here." << endl;
            _nrOfMoves--;
            break;
        }

        _player->pickUp(*item);
        content = nullptr;
        break;
    }

    case 'a': {

        if(shared_ptr<Entity> content = _gameGrid[_player->getY()]._list[_player->getX()].content)
        {
            if(content->getItemType()!="Character"){
                cout << "An Enemy is here" << endl;

            }
            else
            {
                cout << "Nothing to attack here" << endl;
                _nrOfMoves--;                       // not a valid move
                break;
            }

        }
        else
        {
            cout << "You can't attack free loot bozo" << endl;
            _nrOfMoves--;                       // not a valid move
            break;
        }





        /*

        _player->attacking(content.get());             // player attacks

        if(enemy->health <= 0){                 // enemy dead: player wins, clear the tile
            _player->victory(*enemy);
            content = nullptr;
        }
        else{
            enemy->attacking(*_player);         // enemy attacks right after
            if(_player->health <= 0){
                _player->defeat();
            }
            else
                cout << "Attack again or move away?" << endl;
        }
*/
        break;
    }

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

bool Environment::IsDayTime(){
    return _isDaytime;
}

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
 * @brief Environment::PlacePlayer : Assigns a player to the environment. Initially the player is placed at an empty tilw
 * @param p
 */
void Environment::PlacePlayer(shared_ptr<Player> p)
{
    _player = p;

    vector<pair<int,int>> emptyTiles;      // (row, col)
    for(int row = 0; row < _y; row++)
        for(int col = 0; col < _x; col++)
            if(_gameGrid[row]._list[col].content == nullptr)
                emptyTiles.emplace_back(row, col);

    int row, col;
    if(!emptyTiles.empty()){
        tie(row, col) = emptyTiles[_rng() % emptyTiles.size()];
    } else {
        row = _rng() % _y;
        col = _rng() % _x;
    }

    _gameGrid[row]._list[col].content = p;
    p->setPosition(col, row);              // x = col, y = row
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

int Environment::PlayerX()
{
    return _player->getX();
}

int Environment::PlayerY()
{
    return _player->getY();
}

void Environment::movePlayer(int dx, int dy)
{
    int oldX = _player->getX();
    int oldY = _player->getY();
    int x = oldX + dx;
    int y = oldY + dy;

    if(x < 0 || x >= _x || y < 0 || y >= _y){
        cout << "out of index" << endl;
        return;                      // player was never moved, so it stays on the old tile
    }

    _gameGrid[oldY]._list[oldX]._MoveableSpace = nullptr;
    _gameGrid[y]._list[x]._MoveableSpace = _player;
    _player->setPosition(x, y);

    if(_gameGrid[y]._list[x].content != nullptr)
        encounter(x, y);
    qDebug()<<_player->getX()<<"  "<<_player->getY();


    if(shared_ptr<Entity> content = _gameGrid[_player->getY()]._list[_player->getX()].content)
    {
        if(content->getItemType()!="Character"){
            cout << "Nothing to attack here." << endl;
            _nrOfMoves--;                       // not a valid move
        }
        else
        {
            cout << "An enemy is here" << endl;
        }

    }



}

void Environment::encounter(int x, int y)
{
    auto& content = _gameGrid[y]._list[x].content;

    if(dynamic_pointer_cast<Character>(content))
        cout << "An enemy is here. [a]ttack or move away?" << endl;
    else if(dynamic_pointer_cast<Item>(content))
        cout << "There is an item here. [p]ick it up or move on?" << endl;
}