#include "gamewidget.h"
#include "qevent.h"
#include "ui_gamewidget.h"

/**
 * @brief GameWidget::GameWidget
 * @param parent
 * @param e
 * @param p
 */
GameWidget::GameWidget(QWidget *parent, shared_ptr<Environment> e,shared_ptr<Player> p)
    : QWidget(parent)
    , ui(new Ui::GameWidget)
{
    _env=e;///< Assign environment pointer

    _p=p;

    ///< Setup field for text commands
    _command=new QLineEdit(this);
    _command->setPlaceholderText("Type your commands here...");
    _command->setMinimumWidth(350);

    ///< Setup board grid
    _boardGrid=new QGridLayout();


    ///< Setup grid container in which the grid will be displayed
    _boardContainer=new QGroupBox(this);
    _boardContainer->setLayout(_boardGrid);
    _boardContainer->setFixedSize(350,350);
    _boardContainer->setVisible(true);


    ///< Set Layout for inventory display
    _inventoryGrid=new QGridLayout(this);

    ///< Set container for inventory layout
    _inventoryContainer=new QGroupBox(this);
    _inventoryContainer->setLayout(_inventoryGrid);
    _inventoryContainer->setMinimumSize(350,350);
    _inventoryContainer->setVisible(false);

    ///< Setup the output message for the commands
    _commandOutput=new QLabel(this);
    _commandOutput->setText(QString::fromStdString(_env->GetOutputMsg()));
    _commandOutput->setAlignment(Qt::AlignCenter);
    _commandOutput->setWordWrap(true);

    //< setup a bonus output area for combat
    _extraCommandOutput=new QLabel(this);
    _extraCommandOutput->setAlignment(Qt::AlignCenter);
    _extraCommandOutput->setWordWrap(true);


    ///< Setup a label through which the day-night cycle can be displayed
    _dayNightCycle=new QLabel(this);
    _dayNightCycle->setText(QString::fromStdString("<img src='../../assets/graphics/t_0.png' width='50' height='50' />"s));
    _dayNightCycle->setAlignment(Qt::AlignCenter);

    ///< Setup game over message
    _gameOver=new QLabel(this);
    _gameOver->setText("Game Over");
    _gameOver->setAlignment(Qt::AlignCenter);
    _gameOver->setFont(QFont("Arial",20));
    _gameOver->setVisible(false);

    _finalCoinScore=new QLabel(this);
    _finalCoinScore->setWordWrap(true);
    _finalCoinScore->setVisible(false);

    ///< Setup game won message
    _gameWon=new QLabel(this);
    _gameWon->setText("You Won !");
    _gameWon->setAlignment(Qt::AlignCenter);
    _gameWon->setFont(QFont("Arial",30));
    _gameWon->setVisible(false);


    _Layout=new QVBoxLayout(this);

    _Layout->addWidget(_dayNightCycle);
    _Layout->addWidget(_boardContainer);
    _Layout->addWidget(_inventoryContainer);
    _Layout->addWidget(_gameWon);
    _Layout->addWidget(_finalCoinScore);
    _Layout->addWidget(_gameOver);
    _Layout->addWidget(_extraCommandOutput);
    _Layout->addWidget(_commandOutput);
    _Layout->addWidget(_command);

    ///< Set the size to fixed dimensions


    this->setBaseSize(370,500);
    this->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::MinimumExpanding);

    ///< Setup the Ui with the given settings
    ui->setupUi(this);
}

/**
 * @brief GameWidget::keyPressEvent
 * @param event
 */
void GameWidget::keyPressEvent(QKeyEvent *event)
{
    /// If the enter/return key was pressed
    if( event->text()=='\r' && _command->text()!="")
    {
        QChar commandInit{_command->text().at(0)};///< Get the first character in the command
        _env->ReceiveCommand(commandInit);///< Have environment execute the command
        _commandOutput->setText(QString::fromStdString(_env->GetOutputMsg()));///< Showcase the output for the command
        _extraCommandOutput->setText(QString::fromStdString(_env->GetOutputMsgBonus()));///> Showcase bonus output separately, above the main output text

        if(_env->IsDayTime())
        {
            _dayNightCycle->setText(QString::fromStdString("<img src='../../assets/graphics/t_0.png' width='50' height='50' />"s));
        }
        else
        {
            _dayNightCycle->setText(QString::fromStdString("<img src='../../assets/graphics/t_1.png' width='50' height='50' />"s));
        }
        /// If all themonsters have been defeated
        if(_env->hasWon())
            WinGame();///< Show Win message
        /// Else If the player character's health is equal to or less than 0
        else if(_env->hasLost())
            LoseGame();///< Show Lose message
        ///Else
        else{
            ///If the command was to open the inventory
            if(commandInit=='i')
            {
                _boardContainer->setVisible(false);///< Hide game board
                _inventoryContainer->setVisible(true);///< Show inventory
                UpdateInventory();///< Update the information in the inventory

            }
            ///Else if the command was to show the board again
            else if(commandInit=='l')
            {
                _inventoryContainer->setVisible(false);///< Hide inventory
                _boardContainer->setVisible(true);///< Show Board
            }
            ///Else if the command was to close the game
            else if (commandInit=='e')
                this->close();///< Close this window



            /// if the board is visisble
            if(_boardContainer->isVisible())
                UpdateBoard();///< Reset the grid (with the player character's coordinates) to reset the board's changes
        }
        _command->setText("");///< Clear command field

        this->adjustSize();
    }
}


bool GameWidget::Confirm()
{
    /// Generate confirmation popup
    QMessageBox::StandardButton confirm = QMessageBox::warning(this, "Closing message prompt",
                                                           "Are you sure you want to close the game?",
                                                           QMessageBox::No | QMessageBox::Yes);

    ///If the user selected to close the game
    if (confirm == QMessageBox::Yes)
    {
        return true;///< accept closing request
    }
    ///Else
    else
        return false; ///< deny closing request

}

void GameWidget::closeEvent(QCloseEvent *event)
{
    ///If the player made a valid request to close the game
    if(Confirm())
        event->accept();///< close the game
    else
        event->ignore();///< keep game open

}


void GameWidget::ClearGrid(QGridLayout *q)
{
    ///< While thee are still items saved on the grid layout
    while( q->count() )
    {
        QWidget* widget = q->itemAt(0)->widget();///< Try to retireve the first widget item in the grid
        if( widget )///< If the widget item was succesfully retrieved
        {
            q->removeWidget(widget);///< Remove from view
            delete widget;///< Delete pointer to it
            /// After this item is deleted, the next one automatically takes its place
        }
    }
}

/**
 * @brief GameWidget::UpdateBoard
 * @param initX
 * @param initY
 */
void GameWidget::UpdateBoard()
{

    ///Remove all previous tiles in the widget
    ClearGrid(_boardGrid);

    int initX = _env->PlayerX();
    int initY = _env->PlayerY();

    /// Calculate the top-left coordinates of the visible 5x5 window
    int startX = std::max(0, std::min(initX - 2, _env->Width() - 5));
    int startY = std::max(0, std::min(initY - 2, _env->Height() - 5));

    /// Draw the visible 5x5 area
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            int tileX = startX + i;
            int tileY = startY + j;

            /// Draw the base tile
            _boardGrid->addWidget(new TileSprite("tile"), i, j, 1, 1);

            /// Check whether the tile contains an entity
            Content possibleContent = _env->getTileContent(tileX, tileY);

                if (possibleContent.contentType== "item")
                {
                    /// Draw item icon
                    _boardGrid->addWidget(new TileSprite("item"), i, j, 1, 1);
                }
                else if (possibleContent.contentType == "character")
                {
                    shared_ptr<Character> characterRef= make_shared<Character>(_env->getEnemy(possibleContent.index));
                    /// Draw character sprite
                    _boardGrid->addWidget(
                        new TileSprite(to_string(static_cast<int>(characterRef->getRace()))),
                        i, j, 1, 1);
                }

        }
    }

    /// Calculate player's position relative to the rendered window
    int pRX = initX - startX;
    int pRY = initY - startY;

    _boardGrid->addWidget(
        new TileSprite(to_string(static_cast<int>(_p->getRace()))),
        pRX, pRY, 1, 1);

    /// Draw the player pointer
    _boardGrid->addWidget(new TileSprite("p"), pRX, pRY, 1, 1);///< draw a marker at the original coordinates


}

/**
 * @brief GameWidget::UpdateInventory
 */
void GameWidget::UpdateInventory()
{
    /// Remove all previous information in the widget
    ClearGrid(_inventoryGrid);

    ///Retrieve player stats
    //NOT IMPLEMENTED YET. APPEND INFO ONCE IT IS RETRIEVED IN THE FOLLOWING WIDGETS ( CURRENT VALUES ARE ONLY PLACEHOLDERS )
    string name{_p->getName()};
    int race{static_cast<int>(_p->getRace())};
    int hp{_p->getCurrentHealth()};
    int atk{_p->getACurrentAttack()};
    int def{_p->getCurrentDefence()};
    int strength{_p->getCurrentStrength()};
    int atkC{static_cast<int>(_p->getAttackChance()*100)};
    int defC{static_cast<int>(_p->getDefenceChance()*100)};

    string weaponName{_p->getWeaponName()!=""? _p->getWeaponName() : "none" };
    string armorName{_p->getArmorName()!=""? _p->getArmorName() : "none" };
    string shieldName{_p->getShieldName()!=""? _p->getShieldName() : "none" };
    string ringNames{_p->getRingNames()!=""? _p->getRingNames() : "none" };

    int remainingCapacity{_p->getInventoryWeight()};
    int money{_p->getGold()};

    /// Player portrait
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString("<img src='../../assets/graphics/portraits/portrait_"s+to_string(race)+".png'  height='300' /> "s)),0,0,8,3);///< Add widget with player's name
    ///Basic stats
    string raceString{""};
    switch(race){
    default:
    case 0:
        raceString="Human";
        break;
    case 1:
        raceString="Elf";
        break;
    case 2:
        raceString="Dwarf";
        break;
    case 3:
        raceString="Hobbit";
        break;
    case 4:
        raceString="Orc";
        break;

    }

    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(name + " the "s+raceString)),0,3,1,2);///< Add widget with player's name
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Health : "s+to_string(hp))),1,3,1,2);///< Add widget for the player's current health

    /// Combat stats
    /// Attack
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Atk : "+to_string(atk) + "\n ( " + to_string(atkC)+"%"+" chance to hit )")),2,3,1,2);
    /// Defense
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Def : "s+to_string(def)+ "\n ( " + to_string(defC)+"%"+" chance to parry )")),3,3,1,2);

    /// Equipped items
    QLabel* w=new QLabel(QString::fromStdString(" Weapon : "s+weaponName));
    QLabel* a=new QLabel(QString::fromStdString(" Armor : "s+armorName));
    QLabel* s=new QLabel(QString::fromStdString(" Shield : "s+shieldName));
    QLabel* r=new QLabel(QString::fromStdString(" Rings : "s+ringNames));
    w->setWordWrap(true);
    a->setWordWrap(true);
    s->setWordWrap(true);
    r->setWordWrap(true);

    _inventoryGrid->addWidget(w,4,3,1,2);
    _inventoryGrid->addWidget(a,5,3,1,2);
    _inventoryGrid->addWidget(s,6,3,1,2);
    _inventoryGrid->addWidget(r,7,3,1,2);

    /// Weight capapcity
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Capacity : "s+to_string(remainingCapacity)+" / "+to_string(strength))),9,0);
    /// Money
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Money : "s+to_string(money))),9,4,Qt::AlignRight);///< Add widget for the ammount of money gained
}

/**
 * @brief GameWidget::WinGame
 */
void GameWidget::WinGame()
{

    _inventoryContainer->setVisible(false);///< Hide inventory
    _boardContainer->setVisible(false);///< Hide Board
    _gameWon->setVisible(true);
    _finalCoinScore->setText(QString::fromStdString("Score : "+to_string(_p->getGold())));///Retrieve how many coins the player gathered and display the number
    _finalCoinScore->setVisible(true);
}

/**
 * @brief GameWidget::LoseGame
 */
void GameWidget::LoseGame()
{
    _inventoryContainer->setVisible(false);///< Hide inventory
    _boardContainer->setVisible(false);///< Hide Board
    _gameOver->setVisible(true);
}

/**
 * @brief GameWidget::~GameWidget : destructor
 */
GameWidget::~GameWidget()
{
    ClearGrid(_boardGrid);
    ClearGrid(_inventoryGrid);
    delete ui;
    delete _boardGrid;
    delete _command;
    delete _boardContainer;
    delete _gameOver;
    delete _gameWon;
    delete _inventoryGrid;
    delete _inventoryContainer;
    delete _commandOutput;
    delete _PlayerPortrait;
    delete _Layout;
    delete _finalCoinScore;
    delete  _extraCommandOutput;
    delete _dayNightCycle;

}

/**
 * @brief TileSprite::TileSprite : Class constructor
 * @param fileName
 */
TileSprite::TileSprite(string fileName)
{
    setText(QString::fromStdString("<img src='../../assets/graphics/board/g_"s+fileName+".png' width='70' height='70' />"s));///< make label display an image
    setMinimumSize(70,70);
}

