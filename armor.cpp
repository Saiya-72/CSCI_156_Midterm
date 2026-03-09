//Josiah Brown
//Last Updated: 11:15am 03/06/2025
//Funtions for Armor class

#include <iostream>

#include "armor.h"

using namespace std;

//Mutators
void Armor::setHPIncrease(int i){
    hpIncrease = i;
}

//Accessors
int Armor::getHPIncrease(){
    return hpIncrease;
}