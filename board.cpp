//Josiah Brown
//Last Updated: 9:31pm 03/06/2025
//Funtions for Board class

//A bunch of stuff included because I might use them
#include <iostream>
#include <cstring>
#include <cstdlib>

#include "board.h"

using namespace std;

//Default Constructor
Board::Board(){

    //Setting all tiles to just be spaces - everything is empty
    for(int i = 0; i < 5; i++){
        for(int j = 0; j < 12; j++){
            layout[i][j] = " ";
        }
    }

    /***** Set the predetermined starting locations for special tiles ******/

    //Coins
    layout[0][4] = "C";
    layout[0][8] = "C";
    layout[0][10] = "C";
    layout[1][6] = "C";
    layout[2][4] = "C";
    layout[2][9] = "C";
    layout[3][1] = "C";
    layout[3][5] = "C";
    layout[3][8] = "C";
    layout[4][4] = "C";
    layout[4][8] = "C";

    //Monster tile
    layout[0][0] = "M";

    //Barrowflex
    layout[4][0] = "B";

    //Player
    layout[4][11] = "P";

    //Safe Tile
    layout[1][8] = "*";
    layout[2][1] = "*";
    layout[3][7] = "*";

    //Store tile
    layout[1][3] = "S";
}

//Display the Board - Pretty self explanatory
void Board::display(){

    //Go down the number of rows (5 in all), and display each tile in the row
    for(int i = 0; i < 5; i++){

        //Slightly brute forcing this
        cout << "*************************************************" << endl;
        cout << "|   |   |   |   |   |   |   |   |   |   |   |   |" << endl;
        cout << "| " << layout[i][0] << " | " << layout [i][1] << " | " << layout[i][2] <<
            " | " << layout[i][3] << " | " << layout [i][4] << " | " << layout[i][5] <<
            " | " << layout[i][6] << " | " << layout [i][7] << " | " << layout[i][8] <<
            " | " << layout[i][9] << " | " << layout [i][10] << " | " << layout[i][11] <<
            " |" << endl;
        cout << "|   |   |   |   |   |   |   |   |   |   |   |   |" << endl;
    }

    //Cap the bottom of the board with asterics
    cout << "*************************************************" << endl;
    
}

//I want to be able to clear the display so that it does not
//become cluttered with past boards.
void Board::clear(){
    system("clear");
}

//Get the value of a certain coordinate (for determining pausible actions)
string Board::getCoordinate(int row, int col){
    return layout[row][col];
}

//Set the new value of a coordinate. For instance, suppose I move from (5, 12) to 
//(5, 11). Then, I need to set the new coordinate for player to layout[4][10] and the 
//old coordinate layout[4][11] to " ".
void Board::setCoordinate(int row, int col, string new_value){
    layout[row][col] = new_value;
}