//Josiah Brown
//Last Updated: 12:20pm 03/15/2025
//Header file for NewGame class
//The NewGame class has two "main" functions - one for an actual 
// new game and one for a loaded game (loaded from saved data).

#ifndef NEWGAME_H
#define NEWGAME_H

#include <string>

//Access all the entities 
#include "player.h"
#include "opponent.h"
#include "monster.h"
#include "menu.h"
#include "cheatcodes.h"

using namespace std;

class NewGame{
private:

public:
    // Start up the game!

    //This is the function for a new game
    void PlayGame(int); //If the FIRST int is 0, then it is genuinely a new game
                        //If first int is 1, then it is a load game


    //Delay function for creating suspense
    void delay(int);

    //When two characters enter combat
    void combat(Board&, Player&, Monster&, int&, int&, int&, int&, int&, int&, int&, int&); //Map, player, monster, currRow1, currCol1, newRow1, newCol1, currRow2, currCol2, newRow2, newCol2
    void combat(Board&, Opponent&, Monster&, int&, int&, int&, int&, int&, int&, int&, int&);

};

#endif