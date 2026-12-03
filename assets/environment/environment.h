/**
 * @file environment.h
 * @author Divyam Khatri, Radu Dimitrie Lecca
 * @brief Fle where the properties of the environment are defined
 * @version 1
 */

#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "assets/entity/character.h"
#include "assets/entity/player.h"
#include "assets/entity/entity.h"
#include "assets/environment/tilelist.h"
#include "qobject.h"
#include <random>
#include <vector>

using namespace std;

/**
 * @brief The Environment class : This is the area where data for items and enemies is stored, where the grid board is saved and determines where everything is placed and where the player's input is processed.
 *
 */
class Environment
{
public:
    /**
     * @brief Environment : Constructor. Might need to be deleted from entity.cpp and have it not require a pointer to the player
     * @param p
     */
    Environment();
    /**
     * @brief ReceiveCommand: Function which retrieves text input from the game's UI and executes as a command.
     * This function is used to manage interractions between the player character and other entities in the same place.
     * @param c : command, the first character of the input is taken, as per the assignment's requirements
     */
    void ReceiveCommand(QChar c);
    /**
     * @brief movePlayer
     * @param dx
     * @param dy
     */
    void movePlayer(int dx, int dy);
    /**
     * @brief encounter : Check if the item
     * @param x
     * @param y
     */
    void encounter(int x, int y);
    /**
     * @brief IsDayTime
     * @return the boolean that dictates whether it is day or night
     */
    bool IsDayTime(){return _isDaytime;};
    /**
     * @brief generateMap : Used to generate the map after instantiation. it is used because the environment is initialized in the main function, before the menu opens.
     * This function is used when submitting the dimensions of the board.
     * @param x : width
     * @param y : height
     */
    void generateMap(int length, int width);
    /**
     * @brief Width , Height : Functions used to return the width and height of the board. Used for rendering the board
     * @return
     */
    int Width(){return _x;};
    int Height(){return _y;};
    /**
     * @brief PlacePlayer : Saves a pointer to the player in the environment and places the player somewhere in it
     * @param p : shared pointer to the player
     */
    void PlacePlayer(shared_ptr<Player> p);
    /**
     * @brief PlayerX , PlayerY : Functions that return the player's X and Y coordinates, respectively. Used for render the player on the board
     * @return
     */
    int PlayerX(){return _player->getX();};
    int PlayerY(){return _player->getY();};
    /**
     * @brief getTileEntity : Functions that returns the pointer to the entity at a cetain set of coordinates. Used moreso so that the game UI can access the grid at certain locations to know what to render
     * @param x
     * @param y
     * @return
     */
    Content getTileContent(int x, int y){return _gameGrid[x]._list[y].content;};
    /**
     * @brief getEnemy
     * @param i
     * @return the enemy from the given index
     */
    Character getEnemy( int i){return _enemies[i];};
    /**
     * @brief getItem : returns the item from the given index
     * @param i
     * @return
     */
    Item getItem(int i){return _items[i];};
    /**
     * @brief GetOutputMsg : Returns the output message text
     * @return
     */
    string GetOutputMsg(){return _outputMSG;};
    /**
     * @brief GetOutputMsgBonus : Returns the output message text
     * @return
     */
    string GetOutputMsgBonus(){return _outputMSGBonus;};
    /**
     * @brief hasWon : Function which returns whether the player won the game yet
     * @return
     */
    bool hasWon(){return _won;};
    /**
     * @brief hasWon : Function which returns whether the player lost or not
     * @return
     */
    bool hasLost(){return _lost;};

private:

    /**
     * @brief _x,_y : parameters for the size of the board
     */
    int _x, _y;

    /**
     * @brief _rng : mersenne-twister random number generator. Used to retrieve random numbers
     */
    mt19937 _rng;

    /**
     * @brief canMove : Used when the inventory menu is opened to not allow for the player to move/attack when the inventory menu is open
     */
    bool _canMove;

    /**
     * @brief _won : Used to determine if the player won the game
     */
    bool _won;

    /**
     * @brief _lost : Usedto determine if the player lost the game
     */
    bool _lost;

    /**
     * @brief _outputMSG : Output message that indicates the results of the command to the player.
     */
    string _outputMSG;
    /**
     * @brief _outputMSG2 : Output message used to separate messages in two for certain situations ( ex: for results in combat )
     */
    string _outputMSGBonus;
    /**
     * @brief _nrOfMoves : used to determine how many moves/ commands the player has set. Usedin calculating the day/ night cycle
     */
    int _nrOfMoves;
    /**
     * @brief _isDaytime : If true, it is daytime in game, else it is nightime. Characters have pointers to this variable to use for stat calculations.
     */
    bool _isDaytime;
    /**
     * @brief _player : Pointer to the player character. Player character is instantiated in the main function, thus every other component in the game uses pointers to it, like this one.
     */
    shared_ptr<Player> _player;
    /**
     * @brief _gameGrid : Dynamic 2-dimensional list of smart pointers. Used to determine the position of each entity on the board and their access to other entities for various interactions.
     * An entity can interract with another one when it is to either the left, to the right, above it or below it.
     */
    vector<TileList> _gameGrid;
    /**
     * @brief _items : List of items. The section of the environment's memory where the data for the items is stored and where the pointers on the grid point to for items
     */
    vector<Item> _items;
    /**
     * @brief _enemies: List of enemies. The section of the environment's memory where the data for the enemies is stored and where the pointers on the grid point to for enemies.
     */
    vector<Character> _enemies;
    /**
     * @brief _empty : Entity value used to signify an empty space. All empty spaces point to this to mark a spot the player can walk on.
     */
    Entity _empty;
    /**
     * @brief _barrier : Entity value used to signify the limits of the board . The pointers used to signify the edges of the grid point to this object.
     */
    Entity _barrier;

};

#endif // ENVIRONMENT_H

