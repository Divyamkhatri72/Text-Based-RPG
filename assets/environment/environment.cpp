/**
 * @file environment.cpp
 * @author Divyam Khatri, Radu Dimitrie Lecca
 * @brief The file where the functions of the environment are defiend
 * @version 1
 */
#include "assets/environment/environment.h"
#include "assets/environment/tilelist.h"
#include "qobject.h"
#include <random>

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
    _outputMSGBonus="";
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

    ///Switch between the different possible commands
    switch(c.toLatin1()){

    /// N,S,W,E -> move the player according to the cardinal directions
    case 'N':
        ///If the player can move
        if(_canMove)
        {
            _outputMSG="You walk up north";
            _outputMSGBonus="";
            movePlayer(-1,0);/// Place player 1 tile upwards
        }
        ///Else
        else
            _nrOfMoves--;/// Ignore move, as it is an invalid move

        break;

    case 'E':

        ///If the player can move
        if(_canMove)
        {
            _outputMSG="You go east-ward";
            _outputMSGBonus="";
            movePlayer(0,1);/// Place player 1 tile to the right
        }
        ///Else
        else
            _nrOfMoves--;/// Ignore move, as it is an invalid move
        break;

    case 'W':
        ///If the player can move
        if(_canMove)
        {
            _outputMSG="You go west-ward";
            _outputMSGBonus="";
             movePlayer(0,-1);/// Place player 1 tile to the right
        }
        ///Else
        else
            _nrOfMoves--;/// Ignore move, as it is an invalid move

        break;

    case 'S':
        ///If the player can move
        if(_canMove)
        {   _outputMSG="You go down south";
            _outputMSGBonus="";
            movePlayer(1,0);/// Place player 1 tile downwards
        }
        ///Else
        else
            _nrOfMoves--;/// Ignore move, as it is an invalid move

        break;

    /// p -> pick up item on the ground
    case 'p':
        ///If the player can move
        if(_canMove)
        {
            ///Get the content struct for the item at the player's position
            Content content = getTileContent( _player->getX(),_player->getY());
                ///If said content is for an item
                if(content.contentType=="item"){
                    ///If the player can equip it
                    if(_player->getStrength()-_player->getInventoryWeight()>=_items[content.index].getWeight())
                    {
                        _outputMSG="You grab a "s+_items.at(content.index).getName();
                        _player->pickUp(_items[content.index]);///< Pick the item up
                        _gameGrid[_player->getX()]._list[_player->getY()].content={-1,"empty"};///< Clear content pointing to the item in the list
                    }
                    ///Else
                    else
                    {
                        ///Do nothing
                        _outputMSG="You realised the weight was too much for you to carry.";
                        _nrOfMoves--;/// Ignore move, as it is an invalid move
                    }
                }
                ///Else
                else
                {
                    ///Do nothing
                   _outputMSG="There is nothing of worth here.";
                    _nrOfMoves--;/// Ignore move, as it is an invalid move
                    break;
                }
        }
        ///Else
        else
            _nrOfMoves--;/// Ignore move, as it is an invalid move
        break;

    /// a -> attack enemy
    case 'a':
        ///If the player can move
        if(_canMove)
        {
            ///Get the content struct for the item at the player's position
        Content content = getTileContent( _player->getX(),_player->getY());
            ///If said content is for a character
            if(content.contentType=="character"){
                /// Temporarily replace theplayer's name with something else so it shows up during the messages
                string tempNameReg=_player->getName();
                _player->updateName("You");
                _outputMSG="";
                _outputMSGBonus="";
                ///Player attacks enemy
                _player->attacking(_enemies[content.index],_outputMSG);
                ///Enemy attacks player
                _enemies[content.index].attacking(*_player,_outputMSGBonus);
                ///Player gets their original name value back
                _player->updateName(tempNameReg);

                ///If the enemy was slain
                if(_enemies[content.index].health<=0)
                {
                    _player->victory(_enemies[content.index]);///< collect coins
                    _outputMSG="With one more hit, you struck your foe down, earning you "+to_string(_enemies[content.index].getDefence())+" coins.";
                    _outputMSGBonus="";
                    _gameGrid[_player->getX()]._list[_player->getY()].content={-1,"empty"};///< Clear content pointing to the enemy in the list

                    /// temporarily set the _won value to true
                    _won=true;
                    ///Check every enemy on the board
                    for(Character enemies : _enemies)
                    {
                        /// If any of them are still alive
                        if(!enemies.IsDefeated())
                        {
                            _won=false;///< Mark that the game is still not over
                            break;///< exit the switch
                        }
                    }
                }
            }
            ///Else
            else
            {
                ///Do nothing
                _outputMSG="You swung your weapon at the air.";
                _nrOfMoves--;/// Ignore move, as it is an invalid move
                break;
            }
        }
        ///Else
        else
            _nrOfMoves--;/// Ignore move, as it is an invalid move
         break;

    /// l -> leave the inventory menu
    case 'l':
        ///If the player hasn't won or lost the game yet
        if(!_won && !_lost)
        {
            _outputMSG="Time to get back to your task.";
            _canMove=true;///< Player can move, pickup items and attack enemies when the inventory is closed.
        }
        break;
    /// i -> open the inventory menu
    case 'i':
        ///If the player hasn't won or lost the game yet
        if(!_won && !_lost)
        {
            _outputMSG="You inspect your belongings.";
            _canMove=false;///< the player cannot move, pickup items or attack enemies while the inventory is opened.
        }
        break;
    /// e -> exit the game. The closing of the game widget is managed by the game widget
    case 'e':
        _nrOfMoves--;/// Ignore move, as not allow the exit menu to be used to exploit the day-night cycle
        break;
    default:
        /// Command is not recognised
        _outputMSG="This isn't a proper command. Try something else";
        _nrOfMoves--;/// Ignore move, as it is an invalid move
        break;
    }
    ///> If 5 command were succesfully executed,
    if(_nrOfMoves>=5)
    {
        ///time is switched from day to night
        if(_isDaytime )
        {
            _isDaytime=false;
            /// If the bonus outpout message is empty
            if(_outputMSGBonus=="")
            {
                _outputMSGBonus="The sun has set.";///< Write appropriate message
                ///If the player is an orc
                if(_player->getRace()==Race::Orc)
                    _outputMSGBonus+=" You feel your strength grow amids the darkness.";
            }

        }
        ///or vice-versa
        else
        {
            _isDaytime=true;
            /// If the bonus outpout message is empty
            if(_outputMSGBonus=="")
            {
                 _outputMSGBonus="The sun rose again.";///< Write appropriate message
                ///If the player is an orc
                if(_player->getRace()==Race::Orc)
                    _outputMSGBonus+="The light is making you feel more feeble than before.";
            }
        }
        _nrOfMoves=0;///< reset moves counter
    }

    /// If the player character died
    if(_player->health<=0)
    {
        _lost=true;/// mark game as lost
        _canMove=false;/// do not allow for them to move
    }

    /// If the player won
    if(_won)
        _canMove=false; /// do not allow for them to move

}

/**
 * @brief Environment::setGridSize
 * @param x : width
 * @param y : height
 */

bool Environment::IsDayTime(){
    return _isDaytime;
}

/**
 * @brief Environment::generateMap
 * @param length
 * @param width
 */
void Environment::generateMap(int length, int width)
{
    _gameGrid.clear();///< Clear the board
    _enemies.clear();///< Clear the list of enemies

    ///Save the dimensions of the board
    ///length = tiles per row (columns), width = number of rows
    _x=length;
    _y=width;

    ///Iterate for the number of rows set
    for(int row = 0; row < width; row++){

        TileList list(make_shared<Entity>(_barrier),width);///< Initialize new tilenode list
        /// For each tilenode in list
        for(int col = 0; col < length; col++){
            int roll = _rng() % 10;///< Use mersenne twister to generate a random number between 0-9
            Content content;///< Initialize empty content reference

            /// If the roll is between 0-3 ( 40% chance )
            if(roll < 4)
            {
                content = {-1,"empty"};///< Have content reference be empty
            }
            ///Else  If the roll is between 4-6 ( 30% chance )
            else if(roll < 7)
            {
                Character enemy;///< Initialize new enemy
                enemy.generateNPC();///<Generate the data for it
                _enemies.push_back(enemy);///< Add it to the environment's list of enemies
                content = {static_cast<int>(_enemies.size()-1),"character"};///< Save the index to it as the content's reference
            }
            /// Else, for a roll between 7-9 (30% chance )
            else
            {
                ItemType type = static_cast<ItemType>(_rng() % 8);///< Initialize a random item type
                Item item{type};///< initialize the new item using the item type
                _items.push_back(item);///< Push the item into the list of items
                content = {static_cast<int>(_items.size()-1),"item"};///< Save the index to it as the content's referenc
            }
            list._list[col].content=content;///< Save the content reference at the current tilenode in list
        }
        ///If there is already a tilelist added to the grid as a row
        if(_gameGrid.size()>0)
            _gameGrid.back().BindBelow(list);///< Link list to the last row of tiles
        _gameGrid.push_back(list);///< save list in the grid
    }
}

/**
 * @brief Environment::PlacePlayer : Assigns a player to the environment. Initially the player is placed at an empty tilw
 * @param p
 */
void Environment::PlacePlayer(shared_ptr<Player> p)
{
    _player = p;///< Save reference to player

    vector<pair<int,int>> emptyTiles;/// Initialize vector of empty tiles
    //For every pair of coordinates in the vector
    for(int row = 0; row < _y; row++)
        for(int col = 0; col < _x; col++)
            ///If the pair leads to a space with no content on it
            if(_gameGrid[row]._list[col].content.index==-1)
                emptyTiles.emplace_back(row, col);///< add to the empty tiles vector

    int row, col;///< initialize player's initial coordinates
    ///If the empty tiles vector is not empty
    if(!emptyTiles.empty()){
        tie(row, col) = emptyTiles[_rng() % emptyTiles.size()];///< Assign the iniital player coordinates as the ones of a random empty tile from the empty tiles vector
    }
    ///Else
    else {
        ///Assign coordinates to a random point in the vector
        row = _rng() % _y;
        col = _rng() % _x;
    }

    _gameGrid[row]._list[col].moveableSpace = p;///< place player at said coordinates
    p->setPosition(col, row);///<Set the reference for the player's position (x = col, y = row)
}
/**
 * @brief Environment::getTileEntity
 * @param x
 * @param y
 * @return the shared pointer to the entity at those coordinates
 */
Content Environment::getTileContent( int x, int y)
{

    return _gameGrid[x]._list[y].content;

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

Character Environment::getEnemy( int i){
    return _enemies[i];
}

Item Environment::getItem( int i)
{
    return _items[i];
}

bool Environment::hasWon()
{
    return _won;
}

bool Environment::hasLost()
{
    return _lost;
}

/**
 * @brief Environment::movePlayer
 * @param dx
 * @param dy
 */
void Environment::movePlayer(int dx, int dy)
{

    int oldX = _player->getX();///< Save the old x coordinate of the player
    int oldY = _player->getY();///< Save the old y coordinate of the player
    ///Add the direction x and y coordinates to the old coordinates
    int x = oldX + dx;
    int y = oldY + dy;

    ///If the new coordinates are out of bounds
    if(x < 0 || x >= _x || y < 0 || y >= _y){

        _outputMSG+=",into a stone wall.";
        return; /// Abort this function
    }


    _gameGrid[oldY]._list[oldX].moveableSpace = nullptr;///< Free up the pointer to the old space
    _gameGrid[y]._list[x].moveableSpace = _player;///< Assign the new space to the new player
    _player->setPosition(x, y);///< Set the player's reference position

    ///If the current space is not empty
    if(_gameGrid[y]._list[x].moveableSpace != nullptr)
        encounter(x, y);///< Generate encounter message

}

/**
 * @brief Environment::encounter
 * @param x
 * @param y
 */
void Environment::encounter(int x, int y)
{
    Content content = _gameGrid[x]._list[y].content;///< Get refference to the content of the tilenode

    ///if it's a reference to a character
    if(content.contentType=="character")
        _outputMSG+="\n Someone is here, ready to strike you.[a]ttack them or leave?"; ///< Have message indicate that combat can be initiated
    ///Else if it's a reference to an item
    else if(content.contentType=="item")
    {
        /// Habe message indicate that an item is here and what stat modifiers the item has
        _outputMSG+="\n There is a "+_items[content.index].getName()+" here. [p]ick it up or move on?\n [ Weight:"+to_string(_items[content.index].getWeight());
        if(_items[content.index].getAttackMod()!=0)
            _outputMSG+=" atk:"+to_string(_items[content.index].getAttackMod());
        if(_items[content.index].getDefenceMod()!=0)
            _outputMSG+=" def:"+to_string(_items[content.index].getDefenceMod());
        if(_items[content.index].getHealthMod()!=0)
            _outputMSG+=" hp:"+to_string(_items[content.index].getHealthMod());
        if(_items[content.index].getStrengthMod()!=0)
            _outputMSG+=" str:"+to_string(_items[content.index].getStrengthMod());
        _outputMSG+=" ]";
    }
}


