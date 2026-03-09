//Josiah Brown
//Last Updated: 6:39pm 03/12/2025
//Funtions for CheatCodes class

#include <iostream>

#include "cheatcodes.h"

using namespace std;

//Default Constructor
CheatCodes::CheatCodes(){
    cheats = new int; //One cheat for special weapon
    *cheats = 987; //Default value for the cheat code
}

//Copy Constructor
CheatCodes::CheatCodes(const CheatCodes& originalCheat){
    cheats = new int;
    *cheats = *(originalCheat.cheats);
}

//Overloaded Constructor
CheatCodes::CheatCodes(int a){
    cheats = new int;
    *cheats = a;
}

//Destructor
CheatCodes::~CheatCodes(){
    delete cheats;
}

//Assignment operator - deep copy
CheatCodes& CheatCodes::operator=(const CheatCodes& rhs){
    if (this != &rhs) {        
        delete cheats;             
        cheats = new int;             
        *cheats = *(rhs.cheats);
    }
   
   return *this;
}

//Check to see if a value is the cheat code or not
bool CheatCodes::check(int entry){
    if(entry == *cheats){
        *cheats = 0;
        return true;
    }

    return false;
}