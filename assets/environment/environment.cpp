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
    _outputMSG="You're awake now. Time to begin your journey";
    _canMove=true;
    _lost=false;
    _won=false;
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
        if(_canMove)
        movePlayer(-1,0);
        _outputMSG="You walk up north";
        break;

    case 'E':
        if(_canMove)
        movePlayer(0,1);
        _outputMSG="You go east-ward";
        break;

    case 'W':
        if(_canMove)
        movePlayer(0,-1);
        _outputMSG="You go west-ward";
        break;

    case 'S':
        if(_canMove)
        movePlayer(1,0);
        _outputMSG="You go down south";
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
        _outputMSG="Time to get back to your task.";
        _canMove=true;///< Player can move when the inventory is closed.
        break;
    case 'i':
        _outputMSG="You inspect your belongings.";
        _canMove=false;///< the player cannot move while the inventory is opened.
        break;
    case 'e':
        //exit the game
        return;
        break;
    default:
        /// Command is not recognised, therefore it is no longer counted as a valid move
        _outputMSG="This isn't a proper command. Try something else";
        _nrOfMoves--;
        break;
    }
    ///> If 5 command were succesfully executed, the time is switched from day to night or vice-versa
    if(_nrOfMoves>=5)
    {
        if(_isDaytime)
        {
            _outputMSG="The sun has set.";
            _isDaytime=false;
            if(_player->getRace()==Race::Orc)
                _outputMSG+=" You feel your strength grow amids the darkness.";
        }
        else
        {
            _outputMSG="The sun rose again.";
            _isDaytime=true;
            if(_player->getRace()==Race::Orc)
                _outputMSG+="The light is making you feel more feeble than before.";
        }
        _nrOfMoves=0;
    }

    /// If the player character died
    if(_player->health<=0)
    {
        _lost=true;
        _canMove=false;

    }
    /// If all the enemies were defeated
    if(_enemies.size()<=0)
    {
        _won=true;
        _canMove=false;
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
string Environment::GetOutputMsg()
{
    return _outputMSG;
}

bool Environment::hasWon()
{
    return _won;
}

bool Environment::hasLost()
{
    return _lost;
}

void Environment::movePlayer(int dx, int dy)
{
    int oldX = _player->getX();
    int oldY = _player->getY();
    int x = oldX + dx;
    int y = oldY + dy;

    if(x < 0 || x >= _x || y < 0 || y >= _y){
        _outputMSG+=",into a stone wall.";
        //cout << "out of index" << endl;
        return;                      // player was never moved, so it stays on the old tile
    }

    _gameGrid[oldY]._list[oldX]._MoveableSpace = nullptr;
    _gameGrid[y]._list[x]._MoveableSpace = _player;
    _player->setPosition(x, y);

    if(_gameGrid[y]._list[x].content != nullptr)
        encounter(x, y);

    if(shared_ptr<Entity> content = _gameGrid[_player->getY()]._list[_player->getX()].content)
    {
        if(content->getItemType()!="Character"){
            _outputMSG="You swung your weapon at the air.";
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
         _outputMSG="Someone is here, ready to strike you.[a]ttack them or leave?";
    else if(dynamic_pointer_cast<Item>(content))
        _outputMSG="There is something here. [p]ick it up or move on?";
}


