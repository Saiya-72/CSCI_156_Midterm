//Josiah Brown
//Last Updated: 12:02am 03/07/2025
//Funtions for Monster class


//A bunch of stuff included because I might use them
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <ctime>

#include "monster.h"

using namespace std;

//Default Constructor
Monster::Monster(){
    hp = 75;
}

//Mutators
void Monster::setWeapon(Weapon new_weapon){
    weapon = new_weapon;
}

void Monster::setHP(int health){
    hp = health;
}

//Accessors
int Monster::getCurrentMonsterRow(Board& map){
    int currRow;
    int currCol;

    //Get the current location of the player
    for(int i = 0; i < 5; i++){
        for(int j = 0; j < 12; j++){
            if(map.getCoordinate(i, j) == "M"){
                currRow = i;
                currCol = j;
            }
        }
    }

    return currRow;
}

int Monster::getCurrentMonsterCol(Board& map){
    int currRow;
    int currCol;

    //Get the current location of the player
    for(int i = 0; i < 5; i++){
        for(int j = 0; j < 12; j++){
            if(map.getCoordinate(i, j) == "M"){
                currRow = i;
                currCol = j;
            }
        }
    }

    return currCol;
}

int Monster::getHP(){
    return hp;
}

string Monster::getWeaponName(){
    return weapon.getName();
}

int Monster::getWeaponDamage(){
    return weapon.getDamage();
}

bool Monster::dead(){
    if(hp <= 0)
        return true;
    else
        return false;
}
