//Josiah Brown
//Last Updated: 6:39pm 03/12/2025
//Header file for CheatCodes class
//This class contains a dynamically allocated integer that is mutable and represents
//the cheat code that can unlock a high-powered weapon in the NewGame class

#ifndef CHEATCODES_H
#define CHEATCODES_H

#include <string>
using namespace std;

class CheatCodes{
private:
    int* cheats; //Dynamically allocated integer member variable

public:
    //Constructors
    CheatCodes(); //Default Constructors
    CheatCodes(const CheatCodes&); //Copy Constructors
    CheatCodes(int); //Overloaded constructor

    //Destructor
    ~CheatCodes(); //Needed to avoid a memory leak

    //Operators
    CheatCodes& operator=(const CheatCodes&); //Assignment Operator

    //check to see if one of the cheatcodes
    bool check(int);

};

#endif