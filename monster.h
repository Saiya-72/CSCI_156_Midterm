//Josiah Brown
//Last Updated: 10:27pm 03/06/2025
//Header file for Monster class


#ifndef MONSTER_H
#define MONSTER_H

#include <string>
using namespace std;

#include "weapon.h"
#include "armor.h"
#include "board.h"

class Monster{
private:
    Weapon weapon;
    int hp;

public:
    //Constructors
    Monster();

    //Mutators
    void setWeapon(Weapon);
    void setHP(int);

    //Accessors
    int getCurrentMonsterRow(Board&);
    int getCurrentMonsterCol(Board&);
    int getHP();
    string getWeaponName();
    int getWeaponDamage();

    //Action functions
    bool dead();

};

#endif