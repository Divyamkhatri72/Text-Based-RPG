#include "gamewidget.h"
#include "qevent.h"
#include "ui_gamewidget.h"

/**
 * @brief GameWidget::GameWidget
 * @param parent
 * @param e
 * @param p
 */
GameWidget::GameWidget(QWidget *parent, shared_ptr<Environment> e)
    : QWidget(parent)
    , ui(new Ui::GameWidget)
{
    _env=e;///< Assign environment pointer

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

    ///< Setup game over message
    _gameOver=new QLabel(this);
    _gameOver->setText("Game Over");
    _gameOver->move(200,200);
    _gameOver->setVisible(false);

    ///< Setup game won message
    _gameWon=new QLabel(this);
    _gameWon->setText("You Won !");
    _gameWon->move(200,200);
    _gameWon->setVisible(false);


    _Layout=new QVBoxLayout(this);

    _Layout->addWidget(_boardContainer);
    _Layout->addWidget(_inventoryContainer);
    _Layout->addWidget(_gameWon);
    _Layout->addWidget(_gameOver);
    _Layout->addWidget(_command);




    ///< Set the size to fixed dimensions
    this->setFixedSize(370,480);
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

        /// If there are no more monsters on the board
        if(false)//REPLACE false WITH A CONDITION FROM THE ENVIRONMENT
            WinGame();///< Show Win message
        /// Else If the player character's health is equal to 0
        else if(false)//REPLACE false WITH A REFERENCE TO THE PLAYER'S HEALTH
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
            /// if the board is visisble
            if(_boardContainer->isVisible())
                // USE FUNCTION WHICH TAKES COORDINATES OF PLAYER ON THE BOARD HERE AND REPLACE THE 0'S WITH THE RESULTS OF THAT
                UpdateBoard();///< Reset the grid (with the player character's coordinates) to reset the board's changes
        }
        _command->setText("");///< Clear command field
    }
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
            if (shared_ptr<Entity> possibleContent = _env->getTileEntity(tileX, tileY))
            {
                if (possibleContent->getItemType() == "item")
                {
                    /// Draw item icon
                    _boardGrid->addWidget(new TileSprite("item"), i, j, 1, 1);
                }
                else if (possibleContent->getItemType() == "character")
                {
                    /// Draw character sprite
                    _boardGrid->addWidget(
                        new TileSprite(to_string(possibleContent->getItemSubtype())),
                        i, j, 1, 1);
                }
            }
        }
    }

    /// Calculate player's position relative to the rendered window
    int pRX = initX - startX;
    int pRY = initY - startY;

    /// Draw the player
    _boardGrid->addWidget(new TileSprite("p"), pRX, pRY, 1, 1);///< draw a marker at the original coordinates




    /// For every potential item in a 5x5 area around the initial set of coordinates ( with the deviations from X and Y as references )
    //for ( int i=devX-2;i<=devX+2; i++)
        //for (int j=devY-2;j<=devY+2;j++)
        {

            /*
            /// If the coordinates are not out of bounds
            if ((i&j)>=0 && i<_env->Width() && j<_env->Height())
            {
                 _boardGrid->addWidget(new TileSprite("tile"),i%5,j%5,1,1);///< Draw a grid tile for each valid tilenode
                if(shared_ptr<Entity> possibleContent=_env->getTileEntity(i,j))
                {
                    if(possibleContent->getItemType()=="item") ///< If the tileNode is occupied by an item
                    {
                        _boardGrid->addWidget(new TileSprite("item"),i%5,j%5,1,1); ///< draw the item Icon
                    }

                    if(possibleContent->getItemType()=="character")///< Else if it's a character
                    {
                        ///< Get the character's race and refference to do draw the associated sprite
                        _boardGrid->addWidget(new TileSprite(to_string(possibleContent->getItemSubtype())),i%5,j%5,1,1);//no definitive method to get the race of the character
                    }
                }
            }
            */
        }

    /**
             * if the initX and initY are above 1 and less than (width or height) -1
             * keep them at the center and just render the stuff around them
             *
             *
             */

}

/**
 * @brief GameWidget::UpdateInventory
 */
void GameWidget::UpdateInventory()
{
    /// Remove all previous information in the widget
    ClearGrid(_inventoryGrid);

    ///< Retrieve player stats
    // NOT IMPLEMENTED YET. EITHER HAVE THE DATA SAVED IN THE VARIABLES BELOW OR CHANGE THAT TO STH. ELSE
    string name{""};
    string race{""};
    int hp{0};
    int atk{0};
    int def{0};
    int atkC{0};
    int defC{0};
    string weaponName{"none"};
    string armorName{"none"};
    string shieldName{"none"};
    string ringName{"none"};
    int weightCapacity{0};
    int remainingCapacity{0};
    int money{0};

    /// Basic stats
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Name : "s+name)),0,0,2,1);///< Add widget with player's name
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Race : "s+race)),0,2,2,1);///< Add widget with player's race
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Health : "s+to_string(hp))),1,0,1,4);///< Add widget for the player's current health

    /// Combat stats
    _inventoryGrid->addWidget(new QLabel(" Attack "),2,0,1,1,Qt::AlignCenter);///< Add widgets for attack
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(to_string(atk))),3,0,1,1,Qt::AlignCenter);

    _inventoryGrid->addWidget(new QLabel(" Defense "),2,1,1,1,Qt::AlignCenter);///< Add widgets for defense
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(to_string(def))),3,1,1,1,Qt::AlignCenter);

    _inventoryGrid->addWidget(new QLabel(" Atk. chance "),2,2,1,1,Qt::AlignCenter);///< Add widgets for attack chance
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(to_string(atkC)+"%")),3,2,1,1,Qt::AlignCenter);

    _inventoryGrid->addWidget(new QLabel(" Def. chance "),2,3,1,1,Qt::AlignCenter);///< Add widgets for attack chance
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(to_string(defC)+"%")),3,3,1,1,Qt::AlignCenter);

    /// Equipped items
    _inventoryGrid->addWidget(new QLabel(" Weapon "),4,0,1,1,Qt::AlignCenter);///< Add widgets for the currently equipped weapon
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(weaponName)),5,0,1,1,Qt::AlignCenter);

    _inventoryGrid->addWidget(new QLabel(" Armor "),4,1,1,1,Qt::AlignCenter);///< Add widgets for the currently equipped armor
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(armorName)),5,1,1,1,Qt::AlignCenter);

    _inventoryGrid->addWidget(new QLabel(" Shield "),4,2,1,1,Qt::AlignCenter);///< Add widgets for the currently equipped shield
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(shieldName)),5,2,1,1,Qt::AlignCenter);

    _inventoryGrid->addWidget(new QLabel(" Ring "),4,3,1,1,Qt::AlignCenter);///< Add widgets for the currently equipped ring
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(ringName)),5,3,1,1,Qt::AlignCenter);

    /// Weight capapcity
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Total Capacity : "s+to_string(weightCapacity))),6,0,2,1);
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Remaining Capacity : "s+to_string(remainingCapacity))),6,2,2,1);

    /// Money
    _inventoryGrid->addWidget(new QLabel(QString::fromStdString(" Money : "s+to_string(money))),7,0,4,2,Qt::AlignBottom);///< Add widget for the ammount of money gained
}

/**
 * @brief GameWidget::WinGame
 */
void GameWidget::WinGame()
{
    _inventoryContainer->setVisible(false);///< Hide inventory
    _boardContainer->setVisible(false);///< Hide Board
    _gameWon->setVisible(true);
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
    delete ui;
    delete _boardGrid;
    delete _command;
    delete _boardContainer;
    delete _gameOver;
    delete _gameWon;
    delete _inventoryGrid;
    delete _inventoryContainer;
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

