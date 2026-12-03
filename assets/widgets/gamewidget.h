/**
 * @file gamewidget.h
 * @author Radu Dimitrie Lecca
 * @brief File where the properties of the game window are defined
 * @version 1
 */
#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include "assets/environment/environment.h"
#include "qlabel.h"
#include "qlineedit.h"
#include <QWidget>
#include <QGridLayout>
#include <QGraphicsScene>
#include <QGroupBox>
#include <QMessageBox>

namespace Ui {
class GameWidget;
}
/**
 * @brief The GameWidget class : Class for the widget window used to display the game
 */
class GameWidget : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief GameWidget : Explicit constructor for the widget
     * @param parent
     */
    explicit GameWidget(QWidget *parent = nullptr);
    /**
     * @brief GameWidget : Alternative constructor for assigning the necessary pointers to run the game and generating the widget's contents for the game's UI
     * @param parent : parent widget, will stay null here
     * @param e : pointer to environment
     * @param p : pointer to the player character
     */
    GameWidget(QWidget *parent=nullptr,shared_ptr<Environment> e=nullptr,shared_ptr<Player> p=nullptr);
    /**
     * @brief UpdateBoard : Function which refreshes the grid displayed on the board. Used to update the visuals every time the player inputs a command
     */
    void UpdateBoard();
    /**
    * @brief ~GameWidget : Destructor. Here, all the regular pointers used in the function are deleted once the popup closes
    */
    ~GameWidget();
protected:
    /**
     * @brief keyPressEvent : event for when a key is presssed. Used to determine when a user has finished a command
     * @param event
     */
    void keyPressEvent(QKeyEvent *event) override;
    /**
     * @brief closeEvent : event for when the player writes the command to end the game
     * @param event
     */
    void closeEvent(QCloseEvent *event) override;

private:
    /**
     * @brief ui
     */
    Ui::GameWidget *ui;
    /**
     * @brief _boardGrid : Grid layout component used for displaying the player and any tiles next to them
     */
    QGridLayout *_boardGrid;
    /**
     * @brief _boardContainer : Container for the board grid. Used to control when the grid is visible and how it is positioned on the board
     */
    QGroupBox *_boardContainer;
    /**
     * @brief _inventoryGrid : Grid with labels that display the player's stats and equipment. It is only visible when the player inputs a certain command in the terminal
     */
    QGridLayout *_inventoryGrid;
    /**
     * @brief _inventoryContainer: Container for the inventory display. Used to control where the inventory menu is positioned and its visibility.
     */
    QGroupBox *_inventoryContainer;
    /**
     * @brief _commandOutput : Response for the command written by the player
     */
    QLabel *_commandOutput;
    /**
     * @brief _extraCommandOutput : Additional label used for responses during combat
     */
    QLabel *_extraCommandOutput;
    /**
     * @brief _DayNightCycle : Label used for showcasing the day-night cycle in a readable manner
     */
    QLabel *_dayNightCycle;
    /**
     * @brief _PlayerPortrait : Image of the player character
     */
    QLabel *_PlayerPortrait;
    /**
     * @brief _Layout : Vertical Box layout that automatically arranges the elements in the window
     */
    QVBoxLayout *_Layout;
    /**
     * @brief _command :  Line edit input in which the player types text commands
     */
    QLineEdit *_command;
    /**
     * @brief _env : pointer to the environment. Used to reference what to show on the board
     */
    shared_ptr<Environment> _env;
    /**
     * @brief _p: pointer to the player. Used to show information regarding the player
     */
    shared_ptr<Player> _p;
    /**
     * @brief _gameOver : Label which is only visible when the player loses
     */
    QLabel *_gameOver;
    /**
     * @brief _gameWon : Label which is only visible when the player wins
     */
    QLabel *_gameWon;
    /**
     * @brief _finalCoinScore : shows how many coins did the player earn
     */
    QLabel *_finalCoinScore;
    /**
     * @brief UpdateInventory : Function which refreshes the player's stats on the board. Executed when the inventory opens.
     */
    void UpdateInventory();
    /**
     * @brief ClearGrid : Function used to clear a grid. Employed bith by the inventory and game board
     */
    void ClearGrid(QGridLayout *q);
    /**
     * @brief WinGame : Function which displays the win mesage when the player wins ( defeats all enemies on the board )
     */
    void WinGame();
    /**
     * @brief LoseGame : Function which displays the game over message ( player character is at 0 hp )
     */
    void LoseGame();
    /**
     * @brief Confirm: Function used to confirm whether or not to close the game
     * @return
     */
    bool Confirm();
};

/**
 * @brief The TileSprite class : Custom class for the tiles displayed in the Game window. Implemented to make it easier for tiles to be generated.
 */
class TileSprite: public QLabel
{
public:
    TileSprite( string fileName);
};


#endif // GAMEWIDGET_H
