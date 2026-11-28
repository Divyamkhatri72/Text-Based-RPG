#include "characterselect.h"
#include "qevent.h"
#include "ui_characterselect.h"

/**
 * @brief CharacterSelect::CharacterSelect: constructor definition
 * @param parent
 * @param b
 * @param p
 */
CharacterSelect::CharacterSelect(QWidget *parent,BoardSetup *b, shared_ptr<Player> p)
    : QWidget(parent)
    , ui(new Ui::CharacterSelect)
{
    ///< Assign pointers to the player and board setup menu
    _p=p;
    _b=b;

    ///< Setup instructional label
    _l1=new QLabel(this);
    _l1->setText("What is your name?");
    _l1->move(10,10);


    ///< Setup field where player imputs their character's name
    _name=new QLineEdit(this);
    _name->move(10,30);

    ///< Setup instructional label
    _l2=new QLabel(this);
    _l2->setText("...and of what blood is your flesh?");
    _l2->setAlignment(Qt::AlignCenter);
    _l2->setMaximumWidth(250);
    _l2->setWordWrap(true);
    _l2->move(10,60);

    ///< Setup combobox with race options for the player
    _raceSelect=new QComboBox(this);
    _raceSelect->addItem(" Human");
    _raceSelect->addItem("Elf");
    _raceSelect->addItem("Dwarf");
    _raceSelect->addItem("Hobbit");
    _raceSelect->addItem("Orc");
    _raceSelect->move(10,100);

    ///< Setup button which assigns the function to move to the next step of the process
    _nextBttn=new QPushButton(this);
    connect(_nextBttn,&QPushButton::pressed,this,&CharacterSelect::Next);///< Assigns Next to execute when the button is pressed
    _nextBttn->setText("Proceed");
    _nextBttn->move(10,150);

    ///< Set the size to fixed dimensions
    this->setFixedSize(150,210);

    ///< Setup the Ui with the given settings
    ui->setupUi(this);
}

/**
 * @brief CharacterSelect::Next
 */
void CharacterSelect::Next()
{
    _p->SetDetails(static_cast<Race>(_raceSelect->currentIndex()),_name->text().toStdString());///< Edit player character to match the settings input in the widget
    _b->show();///< Show the board setup window
    this->close();///< Close this window
}

void CharacterSelect::closeEvent(QCloseEvent *event)
{ event->accept(); }

/**
 * @brief CharacterSelect::~CharacterSelect : destructor
 */
CharacterSelect::~CharacterSelect()
{
    delete ui;
    delete _b;
    delete _raceSelect;
    delete _name;
    delete _nextBttn;
    delete _l1;
    delete _l2;
}
