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
    qDebug()<<_items.size();
    /// Count that a move was made pre-amptively
    _nrOfMoves++;
    switch(c.toLatin1()){
    case 'N':
        _outputMSG="You walk up north";
        _outputMSGBonus="";
        if(_canMove)
        movePlayer(-1,0);
        break;

    case 'E':
         _outputMSG="You go east-ward";
        _outputMSGBonus="";
        if(_canMove)
        movePlayer(0,1);
        break;

    case 'W':
        _outputMSG="You go west-ward";
        _outputMSGBonus="";
        if(_canMove)
        movePlayer(0,-1);
        break;

    case 'S':
        _outputMSG="You go down south";
        _outputMSGBonus="";
        if(_canMove)
        movePlayer(1,0);
        break;

    case 'p': {
        Content content = getTileContent( _player->getX(),_player->getY());
            if(content.contentType=="item"){

                if(_player->getStrength()-_player->getInventoryWeight()>=_items[content.index].getWeight())
                {
                    _outputMSG="You grab a "s+_items.at(content.index).getName();
                    _player->pickUp(_items[content.index]);
                    _gameGrid[_player->getX()]._list[_player->getY()].content={-1,"empty"};
                    qDebug()<<_items.size();
                }
                else
                {
                    _outputMSG="You realised the weight was too much for you to carry.";
                }


            }

        else
        {
           _outputMSG="There is nothing of worth here.";
            _nrOfMoves--;                       // not a valid move
            break;
        }
    }
        break;

    case 'a': {
        Content content = getTileContent( _player->getX(),_player->getY());
            if(content.contentType=="character"){
                string tempNameReg=_player->getName();
                _player->updateName("You");
                _outputMSG="";
                _outputMSGBonus="";
                _player->attacking(_enemies[content.index],_outputMSG);
                _enemies[content.index].attacking(*_player,_outputMSGBonus);
                _player->updateName(tempNameReg);
                qDebug()<<_enemies[content.index].health;

                if(_enemies[content.index].health<=0)
                {
                    _player->addGold(_enemies[content.index].getDefence());
                    _outputMSG="With one more hit, you struck your foe down, earning you "+to_string(_enemies[content.index].getDefence())+" coins.";
                     _outputMSGBonus="";
                    _gameGrid[_player->getX()]._list[_player->getY()].content={-1,"empty"};

                    /// If all the enemies were defeated
                    _won=true;
                    for(Character enemies : _enemies)
                    {
                        if(!enemies.IsDefeated())
                        {
                            _won=false;
                            break;
                        }

                    }
                }
            }
            else
            {
                _outputMSG="You swung your weapon at the air.";
                _nrOfMoves--;                       // not a valid move
                break;
            }
        }
         break;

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
        if(_isDaytime )
        {
            _isDaytime=false;

            if(_outputMSGBonus=="")
            {
                _outputMSGBonus="The sun has set.";

                if(_player->getRace()==Race::Orc)
                    _outputMSGBonus+=" You feel your strength grow amids the darkness.";
            }

        }
        else
        {
            _isDaytime=true;
            if(_outputMSGBonus=="")
            {
                 _outputMSGBonus="The sun rose again.";
                if(_player->getRace()==Race::Orc)
                    _outputMSGBonus+="The light is making you feel more feeble than before.";
            }
        }
        _nrOfMoves=0;
    }

    /// If the player character died
    if(_player->health<=0)
    {
        _lost=true;
        _canMove=false;
    }

    if(_won)
        _canMove=false;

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
            Content content;

            if(roll < 4){
                content = {-1,"empty"};   // 0-3: empty (40%)
            }
            else if(roll < 7){       // 4-6: enemy (30%)
                Character enemy;
                enemy.generateNPC();
                _enemies.push_back(enemy);
                content = {static_cast<int>(_enemies.size()-1),"character"};
            }
            else{                    // 7-9: item (30%)
                ItemType type = static_cast<ItemType>(_rng() % 8);
                Item item{type};
                _items.push_back(item);
                content = {static_cast<int>(_items.size()-1),"item"};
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
            if(_gameGrid[row]._list[col].moveableSpace == nullptr)
                emptyTiles.emplace_back(row, col);

    int row, col;
    if(!emptyTiles.empty()){
        tie(row, col) = emptyTiles[_rng() % emptyTiles.size()];
    } else {
        row = _rng() % _y;
        col = _rng() % _x;
    }

    _gameGrid[row]._list[col].moveableSpace = p;
    p->setPosition(col, row);              // x = col, y = row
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

    _gameGrid[oldY]._list[oldX].moveableSpace = nullptr;
    _gameGrid[y]._list[x].moveableSpace = _player;
    _player->setPosition(x, y);

    if(_gameGrid[y]._list[x].moveableSpace != nullptr)
        encounter(x, y);

}

void Environment::encounter(int x, int y)
{
    Content content = _gameGrid[x]._list[y].content;

    if(content.contentType=="character")
        _outputMSG+="\n Someone is here, ready to strike you.[a]ttack them or leave?";
    else if(content.contentType=="item")
    {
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


