//Josiah Brown
//Last Updated: 5:35pm 03/06/2025
//Header file for Armor class

#ifndef ARMOR_H
#define ARMOR_H

#include <string>
using namespace std;

class Armor{
private:
    int hpIncrease = 0;

public:
    //Mutators
    void setHPIncrease(int);

    //Accessors
    int getHPIncrease();

};

#endif