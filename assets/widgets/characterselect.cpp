/**
 * @file characterselect.cpp
 * @author Radu Dimitrie Lecca
 * @brief The file where the functions of the character selection window are defiend
 * @version 1
 */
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
    /// Assign pointers to the player and board setup menu
    _p=p;
    _b=b;

    /// Setup instructional label
    _l1=new QLabel(this);
    _l1->setText("What is your name?");
    _l1->setAlignment(Qt::AlignCenter);

    /// Setup instructional label
    _l2=new QLabel(this);
    _l2->setText("...and of what blood is your flesh?");
    _l2->setAlignment(Qt::AlignCenter);
    _l2->setMaximumWidth(250);
    _l2->setWordWrap(true);

    /// Setup combobox with race options for the player
    _raceSelect=new QComboBox(this);
    _raceSelect->addItem("Human");
    _raceSelect->addItem("Elf");
    _raceSelect->addItem("Dwarf");
    _raceSelect->addItem("Hobbit");
    _raceSelect->addItem("Orc");

    /// Setup button which assigns the function to move to the next step of the process
    _nextBttn=new QPushButton(this);
    connect(_nextBttn,&QPushButton::pressed,this,&CharacterSelect::Next);///< Assigns Next to execute when the button is pressed
    _nextBttn->setEnabled(false);
    _nextBttn->setText("Proceed");

    /// Setup field where player imputs their character's name
    _name=new QLineEdit(this);
    connect(_name,&QLineEdit::textChanged,this,&CharacterSelect::AllowNext);///< Assign AllowNext to execute when the user tyoes a name

    /// Setup picture showcasing the player character
    _picture=new QLabel(this);
    _picture->setText(QString::fromStdString("<img src='../../assets/graphics/portraits/portrait_0.png' width='100'/>"s));
    _picture->setMinimumWidth(100);
    connect(_raceSelect,&QComboBox::currentIndexChanged,this,&CharacterSelect::SwitchPortrait);///< Assign SwitchPortrait to execute when the player changes the race they selected

    /// Setup vertical box layout to arrange all the elements of the widget
    _Layout=new QGridLayout(this);
    _Layout->addWidget(_picture,0,0,5,1,Qt::AlignLeft);
    _Layout->addWidget(_l1,0,1,1,1);
    _Layout->addWidget(_name,1,1,1,1);
    _Layout->addWidget(_l2,2,1,1,1);
    _Layout->addWidget(_raceSelect,3,1,1,1);
    _Layout->addWidget(_nextBttn,4,1,1,1);
    this->setLayout(_Layout);///< Assign as the widget's layout

    /// Set the size to fixed dimensions
    this->setFixedSize(300,230);

    /// Setup the Ui with the given settings
    ui->setupUi(this);
}

/**
 * @brief CharacterSelect::Next
 */
void CharacterSelect::Next()
{
    _p->SetDetails(static_cast<Race>(_raceSelect->currentIndex()),_name->text().toStdString());///< Edit player character to match the settings input in the widget
    _p->setRaceStats();///< Set the base stats based on the player character's race
    _b->show();///< Show the board setup window
    this->close();///< Close this window
}

/**
 * @brief CharacterSelect::AllowNext
 */
void CharacterSelect::AllowNext()
{
    /// If the player did type in their character's name
    if(_name->text()!="")
        _nextBttn->setEnabled(true);///< Allow the player to open the game board setup menu
    else
        _nextBttn->setEnabled(false);///< Keep the button disabled

}
/**
 * @brief CharacterSelect::closeEvent
 * @param event
 */
void CharacterSelect::closeEvent(QCloseEvent *event)
{
    event->accept();
}

/**
 * @brief CharacterSelect::SwitchPortrait
 */
void CharacterSelect::SwitchPortrait(){
    _picture->setText(QString::fromStdString("<img src='../../assets/graphics/portraits/portrait_"s+to_string(_raceSelect->currentIndex())+".png' width='100'/>"s));
}
/**
 * @brief CharacterSelect::~CharacterSelect : destructor
 */
CharacterSelect::~CharacterSelect()
{
    /// Delete pointers to the elements in the widget
    delete ui;
    delete _b;
    delete _raceSelect;
    delete _name;
    delete _nextBttn;
    delete _l1;
    delete _l2;
    delete _Layout;
    delete _picture;
}
