//Josiah Brown
//Last Updated: 11:15am 03/06/2025
//Header file for Weapon class
//This represents the weapon each entity can use. The player, monster, and opponent will all have a weapon of this 
//class.

#ifndef WEAPON_H
#define WEAPON_H

#include <string>
using namespace std;

class Weapon{
private:
    int damage; //How much damage the weapon can deal
    string name;  //The name of the weapon

public:
    //Constructors
    Weapon(); //Default weapon is very weak

    //Mutators
    void setDamage(int); //Set a new damage
    void setName(string); //Set a new name

    //Accessors
    int getDamage();
    string getName();

};

#endif