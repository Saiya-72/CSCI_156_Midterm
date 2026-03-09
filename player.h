//Josiah Brown
//Last Updated: 9:54pm 03/06/2025
//Header file for Player class

#ifndef PLAYER_H
#define PLAYER_H

#include <string>
using namespace std;

//The player has a weapon, armor, and needs to interact with the board
#include "weapon.h"
#include "armor.h"
#include "board.h"

// Other classes such as the opponent and monster will include "player.h" because they are similar to the player
// in that they are moving entities with similar member variables. They also need the files included above.

class Player{
private:
    Weapon weapon;
    Armor armor;
    int hp; //Health points; if they hit zero, the player has died
    int coins; //Coins for purchasing items at the store

public:
    //Constructors
    Player();

    //Mutators
    void setWeapon(Weapon);
    void setArmor(Armor);
    void setHP(int);
    void setCoins(int);

    //Interact with the player's weapon without having to access the weapon class directly
    void setWeaponName(string); 
    void setWeaponDamage(int); 

    //Accessors
    int getCurrentPlayerRow(Board&);
    int getCurrentPlayerCol(Board&);
    int getHP();
    int getCoins();
    string getWeaponName();
    int getWeaponDamage();
    int getArmorHPIncrease();

    //Action functions
    void displayStats(); //Display the user's HP, Armor HP increase, weapon, weapon damage, etc.
    void addCoins(int); //Add coins to the player's coins member variable
    void addHP(int); 
    bool dead(); //Is the player dead?

};

#endif