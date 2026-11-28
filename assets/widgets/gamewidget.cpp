#include "gamewidget.h"
#include "qevent.h"
#include "qlabel.h"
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

    ///< Setup board grid
    _boardGrid=new QGridLayout(this);
    ResetBoard();

    ///< Setup field for text commands
    _command=new QLineEdit(this);
    _command->move(10,580);
    _command->setMinimumWidth(580);

    ///< Set the size to fixed dimensions
    this->setFixedSize(600,650);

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
    if( event->text()=='\r')
    {
        _env->ReceiveCommand(_command->text().at(0));///< Have environment execute the command
        _command->setText("");///< Clear command field
        ResetBoard();///< Reset the grid to match any changes to the board
    }
}

/**
 * @brief GameWidget::DrawTileFor
 * @param envX
 * @param envY
 * @param x
 * @param y
 */
void GameWidget::DrawTileFor(int envX, int envY,int x, int y)
{
    shared_ptr<Entity> toDraw=_env->getTileEntity(envX,envY);///< Try to get the entity at those doordinates

    /// if said entity exists
    if(toDraw!=nullptr)
        ///Draw tile based on what it is ( player, entity, enemy, empty space, )
        _boardGrid->addWidget(new QLabel(static_cast<QString>(typeid(toDraw).name())),x,y,1,1,Qt::AlignLeft); //Placeholder Code. Ellaborate on this later
    /*
     * SET ON GRID (TILENODE POINTER)
     * Get tilenode based on coordinates
     *if node points to empty, set as Empty
     *
     * If node is enemy, set as enemy
     *
     * if node is item, set as item
     *
     * if the node does not exist, don;t display anything
     */

}

/**
 * @brief GameWidget::DrawNeighborsOf
 * @param envX
 * @param envY
 * @param gridInitX
 * @param gridInitCol
 */
void GameWidget::DrawNeighborsOf(int envX, int envY, int gridInitX, int gridInitCol)
{

    DrawTileFor(envX,envY,gridInitX,gridInitCol);///< try to draw tile based on the entity

    ///if there is a tile at those coordinates on the grid board
    if(_env->getTileEntity(envX,envY)!=nullptr)
    {
        DrawTileFor(envX-1,envY,gridInitX-1,gridInitCol);
        DrawTileFor(envX-2,envY,gridInitX-2,gridInitCol);
        DrawTileFor(envX+1,envY,gridInitX+1,gridInitCol);
        DrawTileFor(envX+1,envY,gridInitX+2,gridInitCol);
    }

    /*SET NEIGHBORS (Index x, int Y)
     * Get tilenode based on index
     *
     *
     * SET ON GRID (tilenode)
     *
     * if there is a node to the left of tilenode,
     *      SET ON GRID (prev tile)
     * if there is a node to the right of tilenode,
     *      SET ON GRID (next tile)
     *
     */



}

/**
 * @brief GameWidget::ResetBoard
 */
void GameWidget::ResetBoard()
{
    /* clear grid
     * make a 5 X 5 grid
     *
     *Get player X and Y on te board
     *Try drawing the tiles surrounding the player
     *
     *
     */




    DrawNeighborsOf(0,0,0,2);
    DrawNeighborsOf(1,0,1,2);
    DrawNeighborsOf(2,0,2,2);
    DrawNeighborsOf(3,0,3,2);
    DrawNeighborsOf(4,0,4,2);

}

GameWidget::~GameWidget()
{
    delete ui;
    delete _boardGrid;
    delete _command;
}
