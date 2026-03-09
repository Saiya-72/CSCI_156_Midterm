//Josiah Brown
//Last Updated: 10:36am 03/06/2025
//Header file for Board class
//This class is essentially the map for the game, everything that affects the map
//filters through this class

#ifndef BOARD_H
#define BOARD_H

#include <string>
using namespace std;

class Board{
private:
    //This will represent the values of each getCoordinate
    //in my board
    string layout[5][12];

public:
    //Constructors
    Board(); //Sets up the default board for the game

    //Accessors
    string getCoordinate(int, int); //Get the value of a specific tile on the board
    
    //Mutators
    void setCoordinate(int, int, string); //Override a specific tile's value with something new

    //Display function
    void display();
    //Clear function
    void clear();

};

#endif