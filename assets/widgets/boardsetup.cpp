/**
 * @file boardsetup.cpp
 * @author Radu Dimitrie Lecca
 * @brief The file where the functions of the board setup window are defiend
 * @version 1
 */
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
    ///< Assign pointers to the environment,player and main game menu
    _env=e;
    _p=p;
    _g=g;

    /// Setup instructional label
    _l=new QLabel(this);
    _l->setText("Now, how far and wide shall your journey take you?");
    _l->setAlignment(Qt::AlignCenter);
    _l->setMaximumWidth(250);
    _l->setWordWrap(true);

    //// Setup field where player imputs the width of the board
    _xInput = new QLineEdit(this);
    _xInput->setPlaceholderText("wider than 4");
    _xInput->setValidator(new QIntValidator(0,1000,this));

    /// Setup field where player imputs the height of the board
    _yInput = new QLineEdit(this);
    _yInput->setValidator(new QIntValidator(0,1000,this));
    _yInput->setPlaceholderText("longer than 4");

    /// Setup button which assigns the environment and starts the game
    _startBttn=new QPushButton(this);
    connect(_startBttn,&QPushButton::pressed,this,&BoardSetup::Start);///< Assigns Start to execute when the button is pressed

    /// Assign AllowNext to execute when either size input is filled in
    connect(_xInput,&QLineEdit::textChanged,this,&BoardSetup::AllowNext);
    connect(_yInput,&QLineEdit::textChanged,this,&BoardSetup::AllowNext);
    _startBttn->setText("Begin");

    /// Setup vertical box layout to automatically arrange the game's components
    _vLayout=new QVBoxLayout(this);
    _vLayout->addWidget(_l);
    _vLayout->addWidget(_xInput);
    _vLayout->addWidget(_yInput);
    _vLayout->addWidget(_startBttn);

    this->setLayout(_vLayout);///< Assign it as the widget's layout

    /// Set the size to fixed dimensions
    this->setFixedSize(150,160);

    /// Setup the Ui with the given settings
    ui->setupUi(this);
}

/**
 * @brief BoardSetup::AllowNext
 */
void BoardSetup::AllowNext(){
    /// If both the width and height are larger than 4 ( smaller imputs result in render errors)
    if(_xInput->text().toInt()>4 && _yInput->text().toInt()>4)
        _startBttn->setEnabled(true);///< Allow the player to start the game
    else
        _startBttn->setEnabled(false);///<< keep the button inaccessible
}

/**
 * @brief BoardSetup::Start
 */
void BoardSetup::Start(){

    int x=_xInput->text().toInt();///< Get width from input
    int y=_yInput->text().toInt();///< Get height from input

    _env->generateMap(x,y);///<< Set up the environment's grid with these coordinates
    _env->PlacePlayer(_p);///< Place the player on the board
    _g->show();///< Start game
    _g->UpdateBoard();///< Draw the board at startup ( with the player character in the center of it )
    this->close();///< Close this window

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
    /// Delete pointers to the elements in the widget
    delete ui;
    delete _xInput;
    delete _yInput;
    delete _startBttn;
    delete _l;
    delete _g;
    delete _vLayout;
}
