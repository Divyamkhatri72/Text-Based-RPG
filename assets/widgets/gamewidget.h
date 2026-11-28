#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include "assets/environment/environment.h"
#include "qlineedit.h"
#include <QWidget>
#include <QGridLayout>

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
     * @brief GameWidget : Alternative constructor for assigning the necessary pointers to run the game
     * @param parent : parent widget, will stay null here
     * @param e : pointer to environment
     * @param p : pointer to the player character
     */
    GameWidget(QWidget *parent=nullptr,shared_ptr<Environment> e=nullptr);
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
     * @brief ResetBoard : Function which refreshes the grid displayed on the board. Used to update the visuals every time the player inputs a command
     */
    void ResetBoard();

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
     * @brief DrawTileFor : function used for drawing the entity at certain coordinates in the grid at certain coordinates on the board grid
     * @param envX : x coordinate of the entity in the grid
     * @param envY : y coordinate of the entity in the grid
     * @param gridX : x coordinate on the grid at which the entity will be displayed
     * @param gridY : y coordinate on the grid at which the entity will be displayed
     */
    void DrawTileFor(int envX, int envY,int gridX, int gridY);
    /**
     * @brief DrawNeighborsOf: function used to draw the entity and ones that are to the left and right of it. Used to easily draw the tiles in the grid view when the player character's position is known
     * @param envX : x coordinate of the main entity in the grid
     * @param envY : y coordinate of the main entity in the grid
     * @param gridX : x coordinate on the grid at which the main entity will be displayed
     * @param gridY : y coordinate on the grid at which the main entity will be displayed
     */
    void DrawNeighborsOf(int envX, int envY,int gridInitX, int gridInitY);
};

#endif // GAMEWIDGET_H
