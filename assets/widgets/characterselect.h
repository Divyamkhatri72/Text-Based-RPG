
/**
 * @file characterselect.h
 * @author Radu Dimitrie Lecca
 * @brief File where the properties of the character setup window are defined
 * @version 1
 */
#ifndef CHARACTERSELECT_H
#define CHARACTERSELECT_H

#include "assets/entity/character.h"
#include "assets/widgets/boardsetup.h"
#include "qlabel.h"
#include "qpushbutton.h"
#include <QWidget>
#include <QComboBox>

namespace Ui {
class CharacterSelect;
}

/**
 * @brief The CharacterSelect class : Class for the widget window where the player inputs their character's name and race.
 */
class CharacterSelect : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief CharacterSelect : Explicit constructor for the widget
     * @param parent
     */
    explicit CharacterSelect(QWidget *parent = nullptr);
    /**
     * @brief CharacterSelect : Alternative constructor for assigning the necessary pointers and generating the widget's contents
     * @param parent : parent widget, will stay null here
     * @param b : pointer to the board setup menu
     * @param p : pointer to the player caharacter
     */
    CharacterSelect(QWidget *parent = nullptr,BoardSetup *b=nullptr, shared_ptr<Player> p=nullptr);
    /**
    * @brief ~CharacterSelect : Destructor. Here, all the regular pointers used in the function are deleted once the popup closes
    */
    ~CharacterSelect();

protected:
    /**
     * @brief Next: function which saves the settings for the player character and opens the next window.
     */
    void Next();
    /**
     * @brief closeEvent : manages the act of closing this window
     * @param event
     */
    void closeEvent(QCloseEvent *event);
    /**
     * @brief SwitchPortrait : function which switches the portrait displayed in the menu of the player character's race when they select something else
     */
    void SwitchPortrait();
    /**
     * @brief AllowNext : function which enables the button that opens the next menu when the player assigns a name to their character
     */
    void AllowNext();


private:
    /**
     * @brief ui
     */
    Ui::CharacterSelect *ui;
    /**
     * @brief _b : Pointer to the Board Setup class. Used for opening said window after this one is done setting up
     */
    BoardSetup * _b;
    /**
     * @brief _l1 : Label with instructions for the player
     * @brief _l2 : Label with instructions for the player
     */
    QLabel *_l1;
    QLabel *_l2;
    /**
     * @brief _picture : Label used to showcase a picture with the race of the player character
     */
    QLabel *_picture;
    /**
     * @brief _raceSelect : Combobox from which the player selects their character's race
     */
    QComboBox *_raceSelect;
    /**
     * @brief _name : Line edit input in which the player types their character's name
     */
    QLineEdit *_name;
    /**
     * @brief _nextBttn : button which opens the window for the
     */
    QPushButton *_nextBttn;
    /**
     * @brief _Layout : Grid layout component in which all the items in the widget are placed. Used to arrange them
     */
    QGridLayout *_Layout;
    /**
     * @brief _p : Pointer to the player character stored in the main function. Character is edited based on inputs from this window.
     */
    shared_ptr<Player> _p;

};

#endif // CHARACTERSELECT_H
