//Josiah Brown
//Last Updated: 11:15am 03/06/2025
//Funtions for Weapons class

#include <iostream>

#include "weapon.h"

using namespace std;

//Default weapon is a very weak wooden spoon
Weapon::Weapon(){
    damage = 1;
    name = "Wooden Spoon";
}

//Mutators
void Weapon::setDamage(int d){
    damage = d;
}

void Weapon::setName(string n){
    name = n;
}

//Accessors
int Weapon::getDamage(){
    return damage;
}

string Weapon::getName(){
    return name;
}

