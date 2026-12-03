/**
 * @file boardsetup.h
 * @author Radu Dimitrie Lecca
 * @brief File where the properties of the game board setup window are defined
 * @version 1
 */
#ifndef BOARDSETUP_H
#define BOARDSETUP_H

#include "assets/widgets/gamewidget.h"
#include "qlabel.h"
#include "qlineedit.h"
#include <QWidget>
#include <QPushButton>

namespace Ui {
class BoardSetup;
}

/**
 * @brief The BoardSetup class : Class for the widget window where the player inputs the size of the game board
 */
class BoardSetup : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief BoardSetup : Explicit constructor for the widget
     * @param parent
     */
    explicit BoardSetup(QWidget *parent = nullptr);
    /**
     * @brief BoardSetup : Alternative constructor for assigning the necessary pointers and generating the widget's contents
     * @param parent : parent widget, will stay null here
     * @param g : pointer to game window
     * @param e : pointer to game environment
     * @param p : pointer to player character
     */
    BoardSetup(QWidget *parent = nullptr,GameWidget *g=nullptr, shared_ptr<Environment> e=nullptr, shared_ptr<Player> p=nullptr);
    /**
    * @brief ~BoardSetup : Destructor. Here, all the regular pointers used in the function are deleted once the popup closes
    */
    ~BoardSetup();

protected:
    /**
     * @brief Start : function which sets up the environment and starts the game when executed
     */
    void Start();
    /**
      * @brief closeEvent : event which manages the closing of this popup
      * @param event
      */
    void closeEvent(QCloseEvent *event);
    /**
     * @brief AllowNext : function which enables the button that starts the game only when the player inputs valid coordinates
     */
    void AllowNext();

private:
    /**
     * @brief ui
     */
    Ui::BoardSetup *ui;
    /**
     * @brief _xInput : Line edit input in which the player types the width of the board
     * @brief _yInput : Line edit input in which the player types the height of the board
     */
    QLineEdit *_xInput;
    QLineEdit *_yInput;
    /**
     * @brief _nextBttn : Button which starts the game
     */
    QPushButton *_startBttn;
    /**
     * @brief _l : Label with instructional text
     */
    QLabel *_l;
    /**
     * @brief _g : Pointer to the game window
     */
    GameWidget * _g;
    /**
     * @brief _vLayout : Vertical layout component. All elements in thewidget are placed here to allign them properly
     */
    QVBoxLayout *_vLayout;

    /**
     * @brief _env : Pointer to the environment of the game. Used to set the size of the game board
     */
    shared_ptr<Environment> _env;
    /**
     * @brief _p : Pointer to the player. Used to initialize the player's position in the environment
     */
    shared_ptr<Player> _p;
};

#endif // BOARDSETUP_H
