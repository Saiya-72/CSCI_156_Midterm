//Josiah Brown
//Last Updated: 9:31pm 03/06/2025
//Funtions for Player class


//A bunch of stuff included because I might use them
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <ctime> //Going to use the time to get the random seed for coins

#include "player.h"

using namespace std;

//Default Constructor
Player::Player(){
    coins = 0;
    hp = 50; 
}

//Mutators
void Player::setWeapon(Weapon new_weapon){
    weapon = new_weapon;
}

void Player::setArmor(Armor new_armor){
    armor = new_armor;
    hp += armor.getHPIncrease();
}

void Player::setHP(int health){
    hp = health;
}

void Player::setCoins(int money){
    coins = money;
}

//Accessors
int Player::getCurrentPlayerRow(Board& map){
    int currRow;
    int currCol;

    //Get the current location of the player
    for(int i = 0; i < 5; i++){
        for(int j = 0; j < 12; j++){
            if(map.getCoordinate(i, j) == "P"){
                currRow = i;
                currCol = j;
            }
        }
    }

    return currRow;
}

int Player::getCurrentPlayerCol(Board& map){
    int currRow;
    int currCol;

    //Get the current location of the player
    for(int i = 0; i < 5; i++){
        for(int j = 0; j < 12; j++){
            if(map.getCoordinate(i, j) == "P"){
                currRow = i;
                currCol = j;
            }
        }
    }

    return currCol;
}

int Player::getHP(){
    return hp;
}

int Player::getCoins(){
    return coins;
}

string Player::getWeaponName(){
    return weapon.getName();
}

int Player::getWeaponDamage(){
    return weapon.getDamage();
}

int Player::getArmorHPIncrease(){
    return armor.getHPIncrease();
}

//Displaying information about the player
void Player::displayStats(){
    cout << "==============================================" << endl; // "="'s to make it look all fancy
    cout << "Weapon: " << weapon.getName() << "; Damage: " << weapon.getDamage() << endl;
    cout << "Armor: +" << armor.getHPIncrease() << "HP" << endl;
    if(armor.getHPIncrease() != 0)
        cout << "HP: " << hp << " (with armor increase)" << endl;
    else
        cout << "HP: " << hp << " (no armor)" << endl;
    cout << "Coins: " << coins << endl;
    cout << "==============================================" << endl;

}

void Player::addCoins(int more_coins){
    coins += more_coins;
}

void Player::addHP(int more_hp){
    hp += more_hp;
}

void Player::setWeaponName(string new_name){
    weapon.setName(new_name);
}

void Player::setWeaponDamage(int new_damage){
    weapon.setDamage(new_damage);
}

//Check if the player is dead
bool Player::dead(){
    if(hp <= 0)
        return true;
    else
        return false;
}