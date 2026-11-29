#include "boardsetup.h"
#include "qevent.h"
#include "ui_boardsetup.h"
#include <QIntValidator>
#include <QDebug>

/**
 * @brief BoardSetup::BoardSetup
 * @param parent
 * @param g
 * @param e
 */
BoardSetup::BoardSetup(QWidget *parent, GameWidget *g, shared_ptr<Environment> e, shared_ptr<Player> p)
    : QWidget(parent)
    , ui(new Ui::BoardSetup)
{
    ///< Assign pointers to the environment and main game menu
    _env=e;
    _g=g;
    _p=p;

    ///< Setup instructional label
    _l=new QLabel(this);
    _l->setText("Now, how far and wide shall your journey take you?");
    _l->setAlignment(Qt::AlignCenter);
    _l->setMaximumWidth(250);
    _l->setWordWrap(true);
    _l->move(10,10);

    ////< Setup field where player imputs the width of the board
    _xInput = new QLineEdit(this);
    _xInput->move(10,70);
    _xInput->setValidator(new QIntValidator(0,1000,this));

    ///< Setup field where player imputs the height of the board
    _yInput = new QLineEdit(this);
    _yInput->setValidator(new QIntValidator(0,1000,this));
    _yInput->move(10,100);

    ///< Setup button which assigns the environment and starts the game
    _startBttn=new QPushButton(this);
    connect(_startBttn,&QPushButton::pressed,this,&BoardSetup::Start);///< Assigns Start to execute when the button is pressed
    _startBttn->move(12,130);
    _startBttn->setText("Begin");

    ///< Set the size to fixed dimensions
    this->setFixedSize(150,160);

    ///< Setup the Ui with the given settings
    ui->setupUi(this);
}

/**
 * @brief BoardSetup::Start
 */
void BoardSetup::Start(){

    int x=_xInput->text().toInt();///< Get width from input
    int y=_yInput->text().toInt();///< Get height from input
    ///If both the width and height are larger than 3 ( smaller imputs result in render errors)
    if(_xInput->text().toInt()>3 && _yInput->text().toInt()>3)
    {
        _env->setGridSize(x,y);///<< Set up the environment's grid with these coordinates
        _g->show();///< Start game
        //REPLACE FUNCTION HERE IF PLAYER PLACEMENT FUNCTION HAS CHANGED
        _g->UpdateBoard(_env->Width()/2,_env->Height()/2);///< Draw the board at startup ( with the player character in the center of it )
        this->close();///< Close this window
   }
}

/**
 * @brief BoardSetup::closeEvent
 * @param event
 */
void BoardSetup::closeEvent(QCloseEvent *event)
{
    event->accept();
}

/**
 * @brief BoardSetup::~BoardSetup : destructor
 */
BoardSetup::~BoardSetup()
{
    delete ui;
    delete _xInput;
    delete _yInput;
    delete _startBttn;
    delete _l;
    delete _g;
}
