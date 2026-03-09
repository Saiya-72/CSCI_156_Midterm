//Josiah Brown
//Last Updated: 10:04pm 03/06/2025
//Header file for Opponent class
//This is the type for Barrowflex, the opponent to the player. He was a weapon, armor, and hp.

#ifndef OPPONENT_H
#define OPPONENT_H

#include <string>
using namespace std;

#include "weapon.h"
#include "armor.h"
#include "board.h"

class Opponent{
private:
    Weapon weapon;
    Armor armor;
    int hp;

public:
    //Constructors
    Opponent();

    //Mutators
    void setWeapon(Weapon);
    void setHP(int);

    //Accessors
    int getCurrentOpponentRow(Board&);
    int getCurrentOpponentCol(Board&);
    int getHP();
    string getWeaponName();
    int getWeaponDamage();

    //Action functions
    void addHP(int); //Add hp (can add a negative value)
    bool dead(); //Boolean to determine if the opponent is dead or not

};

#endif