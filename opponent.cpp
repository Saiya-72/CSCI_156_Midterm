//Josiah Brown
//Last Updated: 12:12am 03/07/2025
//Funtions for Opponent class

//A bunch of stuff included because I might use them
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <ctime> //Going to use the time to get the random seed for coins

#include "opponent.h"

using namespace std;

//Default Constructor
Opponent::Opponent(){
    hp = 50; //Same amount of HP as the player
}

//Mutators
void Opponent::setWeapon(Weapon new_weapon){
    weapon = new_weapon;
}

void Opponent::setHP(int health){
    hp = health;
}

//Accessors
int Opponent::getCurrentOpponentRow(Board& map){
    int currRow;
    int currCol;

    //Get the current location of the player
    for(int i = 0; i < 5; i++){
        for(int j = 0; j < 12; j++){
            if(map.getCoordinate(i, j) == "B"){
                currRow = i;
                currCol = j;
            }
        }
    }

    return currRow;
}

int Opponent::getCurrentOpponentCol(Board& map){
    int currRow;
    int currCol;

    //Get the current location of the player
    for(int i = 0; i < 5; i++){
        for(int j = 0; j < 12; j++){
            if(map.getCoordinate(i, j) == "B"){
                currRow = i;
                currCol = j;
            }
        }
    }

    return currCol;
}

int Opponent::getHP(){
    return hp;
}

string Opponent::getWeaponName(){
    return weapon.getName();
}

int Opponent::getWeaponDamage(){
    return weapon.getDamage();
}

void Opponent::addHP(int more_hp){
    hp += more_hp;
}

//Is the opponent dead?
bool Opponent::dead(){
    if(hp <= 0)
        return true;
    else
        return false;
}
