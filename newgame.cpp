//Josiah Brown
//Last Updated: 4:26pm 03/16/2025
//Funtions for Newgame class

//A bunch of stuff included because I might use them
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>
#include <vector>

#include "newgame.h"

using namespace std;

CheatCodes mainCheatCode(345);

//Playing a new game - no load needed
void NewGame::PlayGame(int load){
    //Clear out old inputs; it is time for the game now
    system("clear");
    cout << "It is recommended that you enlarge the display as much as possible for this game." << endl;

    //Variables
    Menu menu;
    int overarcing_option; //Option selected from the menu
    string readyyy; //Empty string for moving past the tutorial page
    Board map; // This is the map on which the actions take place
    Player player; // This is the player
    Opponent Barrowflex; //This is Barrowflex, the opponent
    Monster monster;

    /********** IF a new game **********/
    if(load == 0){

        //Setting up Barrowflex's weapon
        Weapon barrowSword;
        barrowSword.setName("BarrowSword");
        barrowSword.setDamage(10); //Mid damage
        Barrowflex.setWeapon(barrowSword);

        //Declaring Monster and setting up its weapon
        Weapon m_Weapon;
        m_Weapon.setName("Fire, Teeth, and Claws");
        /*
        srand(time(0));
        m_Weapon.setDamage((rand()%5)+7); //The monster's weapon has a somewhat random amount of damage 
                                            //This varries how difficult the game will be each time you play
        */
        m_Weapon.setDamage(10); //For balanced gameplay
        monster.setWeapon(m_Weapon);

    }// End if load == 0

    /********* IF a load game **********/
    else{ //Load = anything but 0

        map.setCoordinate(player.getCurrentPlayerRow(map), player.getCurrentPlayerCol(map), " ");
        map.setCoordinate(Barrowflex.getCurrentOpponentRow(map), Barrowflex.getCurrentOpponentCol(map), " ");
        map.setCoordinate(monster.getCurrentMonsterRow(map), monster.getCurrentMonsterCol(map), " ");


        /***** Save File Format - Barrowflex alive *****/
        //current person row
        //current person column
        //hp
        //coins
        //weapon name
        //weapon damage
        //armor hp increase
        //current monster row
        //current monster column
        //monster hp
        //monster weapon name
        //monster weapon damage
        //current Barrowflex row
        //current Barrowflex column
        //Barrowflex hp
        //Barrowflex weapon name
        //Barrowflex weapon damage

        /*************************************************/
        /***************** Load in Data ******************/
        /*************************************************/

        ifstream savefile("save_state.txt");
        string player_row, player_col, player_hp, player_coins, 
                player_weaponname, player_weapondamage, player_armorhpincrease, 
                monster_row, monster_col, monster_hp, monster_weaponname, monster_weapondamage,
                Barrowflex_row, Barrowflex_col, Barrowflex_hp, Barrowflex_weaponname, 
                Barrowflex_weapondamage;
        vector<string> info; //Vector used here - meets grading requirement

        if (savefile.is_open()) {
            string line;
            //Read in all the data from the file to the vector
            while(getline(savefile, line)){
                info.push_back(line);
            }

            //Assign all the info to their respective string variables       
            player_row = info.at(0);
            player_col = info.at(1);
            player_hp = info.at(2);
            player_coins = info.at(3);
            player_weaponname = info.at(4);
            player_weapondamage = info.at(5);
            player_armorhpincrease = info.at(6);
            monster_row = info.at(7);
            monster_col = info.at(8);
            monster_hp = info.at(9);
            monster_weaponname = info.at(10);
            monster_weapondamage = info.at(11);
            Barrowflex_row = info.at(12);
            Barrowflex_col = info.at(13);
            Barrowflex_hp = info.at(14);
            Barrowflex_weaponname = info.at(15);
            Barrowflex_weapondamage = info.at(16);

            //Cast numeric data to new int variables
            int p_row = stoi(player_row);
            int p_col = stoi(player_col);
            int p_hp = stoi(player_hp);
            int p_coins = stoi(player_coins);
            int p_weapondamage = stoi(player_weapondamage);
            int p_armorhpincrease = stoi(player_armorhpincrease);

            int m_row = stoi(monster_row);
            int m_col = stoi(monster_col);
            int m_hp = stoi(monster_hp);
            int m_weapondamage = stoi(monster_weapondamage);

            int b_row = stoi(Barrowflex_row);
            int b_col = stoi(Barrowflex_col);
            int b_hp = stoi(Barrowflex_hp);
            int b_weapondamage = stoi(Barrowflex_weapondamage);

            savefile.close();

            //Assign all the data to their respective places

            map.setCoordinate(p_row, p_col, "P");
            player.setHP(p_hp);
            player.setCoins(p_coins);
            Weapon p_weapon;
            p_weapon.setName(player_weaponname);
            p_weapon.setDamage(p_weapondamage);
            player.setWeapon(p_weapon);
            Armor p_armor;
            p_armor.setHPIncrease(p_armorhpincrease);
            player.setArmor(p_armor);

            map.setCoordinate(m_row, m_col, "M");
            monster.setHP(m_hp);
            Weapon m_weapon;
            m_weapon.setName(monster_weaponname);
            m_weapon.setDamage(m_weapondamage);
            monster.setWeapon(m_weapon);
            
            map.setCoordinate(b_row, b_col, "B");
            Barrowflex.setHP(b_hp);
            Weapon b_weapon;
            b_weapon.setName(Barrowflex_weaponname);
            b_weapon.setDamage(b_weapondamage);
            Barrowflex.setWeapon(b_weapon);
        } 

        //Couldn't read the file for some reason
        else {
            // Display an error message if the file could not be opened
            cerr << "Error: Could not open file." << endl;
            cout << "Redirecting to New Game...." << endl;

            string nothing;
            cout << "(Enter anything to coninue)" << endl;
            cin >> nothing;

            //If can't load data, just start a new game        
            PlayGame(0);
        }
    }


    //Tutorial
    cout << "======================================================================================" << endl;
    cout << "Assuming you have read all the rules, we will jump right in with a quick tutorial!" << endl;
    cout << "At the beginning of each turn, you will be given as menu that looks as follows:" << endl;
    menu.showOptions();
    cout << "Then, you will select an option." << endl;
    cout << "Your goal is to collect coins, buy gear, and defeat the monster before Barrowflex can!" << endl;
    cout << "======================================================================================" << endl;
    cout << "Ready? (Enter anything to continue)" << endl;
    cin >> readyyy; //Read in input into a useless variable, just want to pause so the player can read the tutorial

    /******** Begin the Game!! *******/
    while(player.dead() == false && monster.dead() == false)
    { //While the player has not died or defeated the monster
    
        // Start!
        system("clear"); //Clearing the screen allows the display to look more game-like as it will not 
                        //clog up the command prompt with maps, data, etc
        map.display(); //Display the board on a cleared screen
        menu.showOptions(); //Display the options available to the user up front
        cin >> overarcing_option;
        //I use this block for almost every "cin" to check that the correct type has been entered
        //It is very useful
        if (cin.fail())
        {
            cout << "ERROR -- You did not enter an integer";

            // get rid of failure state
            cin.clear(); 
            
            // discard 'bad' character(s) 
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }//end if cin fails

        //Determine where everyone is:
        int Player_currRow = player.getCurrentPlayerRow(map);
        int Player_currCol = player.getCurrentPlayerCol(map);
        int Barrowflex_currRow; //I will check where the opponent is after checking that he is alive
        int Barrowflex_currCol;
        int Monster_currRow = monster.getCurrentMonsterRow(map);
        int Monster_currCol = monster.getCurrentMonsterCol(map);

        /***********************************/
        //Determine where everyone is going//
        /***********************************/

        //Player new row and column
        //Defining the new's
        int Player_newRow;
        int Player_newCol;

        //Monster new row and column
        //defining the new's
        int Monster_newRow;
        int Monster_newCol;

        //Opponent new row and column
        //defining the new's
        int Barrowflex_newRow;
        int Barrowflex_newCol;

        string direction;

        if(overarcing_option == 1) //Option 1 is move
        {
            //If Barrowflex is still alive, then have him move etc.
            if(Barrowflex.dead() == false){
                //Where Barrowflex is now
                Barrowflex_currRow = Barrowflex.getCurrentOpponentRow(map);
                Barrowflex_currCol = Barrowflex.getCurrentOpponentCol(map);
                
                //Opponent new row and column
                /* The opponent will always follow the Monster */
                int goRow = monster.getCurrentMonsterRow(map);
                int goCol = monster.getCurrentMonsterCol(map);

                //Determining where Barrowflex will move based on where the monster is and where the boarders
                // of the map are
                if(goCol > Barrowflex_currCol && Barrowflex_currCol < 11)
                    direction = "D";
                else if(goCol < Barrowflex_currCol && Barrowflex_currCol > 0)
                    direction = "A";
                else if(goCol == Barrowflex_currCol && goRow > Barrowflex_currRow && Barrowflex_currRow < 4)
                    direction = "S";
                else if(goCol == Barrowflex_currCol && goRow < Barrowflex_currRow && Barrowflex_currRow > 0 && Barrowflex_currCol < 11)
                {
                    //This is to make Barrowflex follow the monster more slowly, giving the player a chance to catch up
                    srand(time(0));
                    if(rand()%4+1 == 1) // rand()%3+1 to make the game more difficult  
                        direction = "W"; 
                    else
                        direction = "D";
                }
                else
                    direction = "N"; //Null direction, don't move at all

                //Determining what the direction means as far as assigning coordinates
                if(direction == "W"){
                    Barrowflex_newRow = Barrowflex_currRow-1;
                    Barrowflex_newCol = Barrowflex_currCol;
                }
                else if(direction == "S"){
                    Barrowflex_newRow = Barrowflex_currRow+1;
                    Barrowflex_newCol = Barrowflex_currCol;
                }
                else if(direction == "D"){
                    Barrowflex_newRow = Barrowflex_currRow;
                    Barrowflex_newCol = Barrowflex_currCol+1;
                }
                else if(direction == "A"){
                    Barrowflex_newRow = Barrowflex_currRow;
                    Barrowflex_newCol = Barrowflex_currCol-1;
                }
                else{ //direction = "N"
                    //No movement, new coordinates = old coordinates
                    Barrowflex_newRow = Barrowflex_currRow;
                    Barrowflex_newCol = Barrowflex_currCol;
                }

            } //end if Barrowflex not dead

        else
        {//if Barrowflex is dead
            Barrowflex.setHP(-100); //Reaffirm that Barrowflex is dead for peace of mind
            
            //Find an empty tile to dispose of "B" from the board
            if((map.getCoordinate(0, 11) != "P") && (map.getCoordinate(0, 11) != "M"))
            {
                Barrowflex_currRow = 0; 
                Barrowflex_currCol = 11;
                map.setCoordinate(0, 11, " ");
            }
            else if((map.getCoordinate(0, 0) != "P") && (map.getCoordinate(0, 0) != "M"))
            {
                Barrowflex_currRow = 0; 
                Barrowflex_currCol = 0;
                map.setCoordinate(0, 0, " ");
            }   
            else{
                Barrowflex_currRow = 4; 
                Barrowflex_currCol = 0;
                map.setCoordinate(4, 0, " ");
            }

            //Set the new coordinates to the old coordinates, can move if dead
            Barrowflex_newRow = Barrowflex_currRow;
            Barrowflex_newCol = Barrowflex_currCol;
            
        } //end if Barrowflex dead

        //Monster move
        srand(time(0));
        int dir = rand()%4+1; //The monster moves at random

        //Determine where the monster will go with a random direction making sure is stays within
        //the boarders of the map
        if(dir == 1 && Monster_currRow>0)
            direction = "W";
        else if(dir == 1 && Monster_currRow>=0)
            direction = "S";

        else if(dir == 2 && Monster_currRow<4)
            direction = "S";
        else if(dir == 2 && Monster_currRow>=4)
            direction = "W";

        else if(dir == 3 && Monster_currCol>0)
            direction = "A";
        else if (dir == 3 && Monster_currCol<=0)
            direction = "D";
        
        else if(dir == 4 && Monster_currCol < 11)
            direction = "D";
        else if(dir == 4 && Monster_currCol >= 11)
            direction = "A";
        else
            direction = "N"; //Don't move
        

        //Determine where the monster goes based on the direction string
        if(direction == "W"){
            Monster_newRow = Monster_currRow-1;
            Monster_newCol = Monster_currCol;
        }
        else if(direction == "S"){
            Monster_newRow = Monster_currRow+1;
            Monster_newCol = Monster_currCol;
        }
        else if(direction == "D"){
            Monster_newRow = Monster_currRow;
            Monster_newCol = Monster_currCol+1;
        }
        else if(direction == "A"){
            Monster_newRow = Monster_currRow;
            Monster_newCol = Monster_currCol-1;
        }
        else{ //Direction = "N"
            //Old coordinates = new coordinates
            Monster_newRow = Monster_currRow;
            Monster_newCol = Monster_currCol;
        }
    

        /************ Player Turn *************/
        bool valid_movement = false;

        //Getting the new's
        system("clear");
        map.display();

        //Only display the options that are available
        //For example: if the player is on the far-right side of the board, then don't display an 
        //option to go right - otherwise the player would leave the board and cause a segementation error
        cout << "Where would you like to move?" << endl;
        if(Player_currRow > 0)
            cout << "\"w\" for forwards (up)" << endl;
        if(Player_currCol > 0)
            cout << "\"a\" for left" << endl;
        if(Player_currRow < 4)
            cout << "\"s\" for backwards (down)" << endl;
        if(Player_currCol < 11)
            cout << "\"d\" for right" << endl;
        cout << "Enter as a lowercase character: "; /******************************************************************/
                                                    /* Lowercase because Prof. Stanley doesn't like having to move    */
                                                    /* his pinky over to hit shift. I remember that much from lecture.*/
                                                    /******************************************************************/

        while(valid_movement == false) //While the player is entering bad input, loop the option
        {
            cin >> direction;
            //Check for valid input
            if (cin.fail())
            {
                cout << "ERROR -- You did not enter an integer";

                // get rid of failure state
                cin.clear(); 
                
                // discard 'bad' character(s) 
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            if((direction == "w") && (Player_currRow > 0)){
                Player_newRow = Player_currRow-1;
                Player_newCol = Player_currCol;
                valid_movement = true;
            }

            else if((direction == "s") && (Player_currRow < 4)){
                Player_newRow = Player_currRow+1;
                Player_newCol = Player_currCol;
                valid_movement = true;
            }
            else if((direction == "d") && (Player_currCol < 11)){
                Player_newRow = Player_currRow;
                Player_newCol = Player_currCol+1;
                valid_movement = true;
            }
            else if((direction == "a") && (Player_currCol > 0)){
                Player_newRow = Player_currRow;
                Player_newCol = Player_currCol-1;
                valid_movement = true;
            }
            else{ 
                //Give the player an option to try again if they enter bad input
                cout << "Not a valid direction. Please enter another direction: " << endl;
            }
        }

        /************************************/
        /**** Encountering Special Tiles ****/
        /************************************/

        if(map.getCoordinate(Player_newRow, Player_newCol) != " ") //If the player lands on a tile that is not empty
        {
            //Contains coins
            if(map.getCoordinate(Player_newRow, Player_newCol) == "C")
            {
                system("clear");
                map.display();
                srand(time(0));
                int new_coins = (rand() % 10) + 1; //Random number of coins within reason

                cout << "You get " << new_coins << " coins!!" << endl;

                player.addCoins(new_coins);

                string nothing;
                cout << "Enter anything to continue" << endl;
                cin >> nothing;
                system("clear");
            }

            //Safe tile - interactions are null
            else if(map.getCoordinate(Player_newRow, Player_newCol) == "*")
            {
                //Do nothing - The Monster just doesn't come to this location
            }

            //This is the store.. Hold on tight, this gets nitty-gritty with if-else statements
            else if(map.getCoordinate(Player_newRow, Player_newCol) == "S")
            {
                //When you enter the store, clear the map
                system("clear");

                //Overarcing option, buy something or leave
                int option_overarcing = 0;
                cout << "You enter the store!" << endl;

                while(option_overarcing != 3){
                    cout << "1 Purchase Armor           (" << player.getCoins() << " coins in inventory)" << endl; //Display the number of coins
                                                                                                                   // the user has.
                    cout << "2 Purchase Weapon" << endl;
                    cout << "3 Leave" << endl;
                    cout << "What would you like to do? (Enter an integer)" << endl;
                    cin >> option_overarcing;
                    //Check for valid input
                    if (cin.fail())
                    {
                        cout << "ERROR -- You did not enter an integer";

                        // get rid of failure state
                        cin.clear(); 
                        
                        // discard 'bad' character(s) 
                        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    }
                    system("clear");

                    /********* Buying Armor ********/
                    if(option_overarcing == 1){
                        cout << "Buy some armor! (One set per person)" << endl;

                        bool quit = false;
                        while(quit != true){
                            cout << "1 Leather Armor -> 5 coins           (" << player.getCoins() << " coins in inventory)" << endl;
                            cout << "2 Steel Armor -> 10 coins" << endl;
                            cout << "3 Enchanted Armor -> 15 coins" << endl;
                            cout << "4 Leave" << endl;
                            cout << "What would you like to buy? (Enter an integer)" << endl;

                            int armorToBuy;
                            cin >> armorToBuy;
                            //Check for valid input
                            if (cin.fail())
                            {
                                cout << "ERROR -- You did not enter an integer";

                                // get rid of failure state
                                cin.clear(); 
                                
                                // discard 'bad' character(s) 
                                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            }
                            system("clear");

                            /*************** Buying different armors ****************/

                            if((armorToBuy == 1) && (player.getCoins() >= 5)){
                                cout << "You bought Leather Armor!" << endl;
                                player.addCoins(-5);
                                Armor leatherArmor;
                                leatherArmor.setHPIncrease(2);
                                player.setArmor(leatherArmor);
                                quit = true;
                            }
                            else if((armorToBuy == 1) && (player.getCoins() < 5)){
                                cout << "=================" << endl;
                                cout << "Not enough coins!" << endl;
                                cout << "=================" << endl << endl;
                            }

                            else if((armorToBuy == 2) && (player.getCoins() >= 10)){
                                cout << "You bought Steel Armor!" << endl;
                                player.addCoins(-10);
                                Armor steelArmor;
                                steelArmor.setHPIncrease(5);
                                player.setArmor(steelArmor);
                                quit = true;
                            }
                            else if((armorToBuy == 2) && (player.getCoins() < 10)){
                                cout << "=================" << endl;
                                cout << "Not enough coins!" << endl;
                                cout << "=================" << endl << endl;
                            }

                            else if((armorToBuy == 3) && (player.getCoins() >= 15)){
                                cout << "You bought Enchanted Armor!" << endl;
                                player.addCoins(-15);
                                Armor enchantedArmor;
                                enchantedArmor.setHPIncrease(10);
                                player.setArmor(enchantedArmor);
                                quit = true;
                            }
                            else if((armorToBuy == 3) && (player.getCoins() < 15)){
                                cout << "=================" << endl;
                                cout << "Not enough coins!" << endl;
                                cout << "=================" << endl << endl;
                            }

                            //If wants to leave, then break
                            else if(armorToBuy == 4){
                                quit = true;
                                break;
                            }

                            else{
                                //quit equals false, so if bad input is entered, just go to the next loop
                                //without consequence
                                //Do nothing
                            }
                        }
                    }

                    /************ Buying a weapon ***********/
                    else if(option_overarcing == 2){
                        cout << "Buy a weapon! (One per person)" << endl;

                        bool quit = false;
                        while(quit != true){
                            cout << "1 Dagger -> 3 coins           (" << player.getCoins() << " coins in inventory)" << endl;
                            cout << "2 Sword -> 5 coins" << endl;
                            cout << "3 Longsword -> 10 coins" << endl;
                            cout << "4 Mighty Spear -> 15 coins" << endl;
                            cout << "5 Powerful Axe -> 20 coins" << endl;
                            cout << "6 Legendary Axe -> 25 coins" << endl;
                            cout << "7 Leave" << endl;
                            cout << "8 Enter Cheat Code" << endl;
                            cout << "What would you like to buy? (Enter an integer)" << endl;

                            int toBuy;
                            cin >> toBuy;
                            //Check for bad input
                            if (cin.fail())
                            {
                                cout << "ERROR -- You did not enter an integer";

                                // get rid of failure state
                                cin.clear(); 
                                
                                // discard 'bad' character(s) 
                                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            }
                            system("clear");

                            /*********** Buying different weapons ************/

                            // Bought Dagger
                            if((toBuy == 1) && (player.getCoins() >= 3)){
                                cout << "You bought the Dagger!" << endl;
                                player.addCoins(-3);
                                player.setWeaponDamage(2);
                                player.setWeaponName("Dagger");
                                quit = true;
                            }
                            else if((toBuy == 1) && (player.getCoins() < 3)){
                                cout << "=================" << endl;
                                cout << "Not enough coins!" << endl;
                                cout << "=================" << endl << endl;
                            }

                            // Bought Sword
                            if((toBuy == 2) && (player.getCoins() >= 5)){
                                cout << "You bought the Sword!" << endl;
                                player.addCoins(-5);
                                player.setWeaponDamage(4);
                                player.setWeaponName("Sword");
                                quit = true;
                            }
                            else if((toBuy == 2) && (player.getCoins() < 5)){
                                cout << "=================" << endl;
                                cout << "Not enough coins!" << endl;
                                cout << "=================" << endl << endl;
                            }

                            // Bought Longsword
                            if((toBuy == 3) && (player.getCoins() >= 10)){
                                cout << "You bought the Longsword!" << endl;
                                player.addCoins(-10);
                                player.setWeaponDamage(6);
                                player.setWeaponName("Longsword");
                                quit = true;
                            }
                            else if((toBuy == 3) && (player.getCoins() < 10)){
                                cout << "=================" << endl;
                                cout << "Not enough coins!" << endl;
                                cout << "=================" << endl << endl;
                            }

                            // Bought Mighty Spear
                            if((toBuy == 4) && (player.getCoins() >= 15)){
                                cout << "You bought the Mighty Spear!" << endl;
                                player.addCoins(-15);
                                player.setWeaponDamage(8);
                                player.setWeaponName("Mighty Spear");
                                quit = true;
                            }
                            else if((toBuy == 4) && (player.getCoins() < 15)){
                                cout << "=================" << endl;
                                cout << "Not enough coins!" << endl;
                                cout << "=================" << endl << endl;
                            }

                            // Bought Powerful Axe
                            if((toBuy == 5) && (player.getCoins() >= 20)){
                                cout << "You bought the Powerful Axe!" << endl;
                                player.addCoins(-20);
                                player.setWeaponDamage(10);
                                player.setWeaponName("Powerful Axe");
                                quit = true;
                            }
                            else if((toBuy == 5) && (player.getCoins() < 20)){
                                cout << "=================" << endl;
                                cout << "Not enough coins!" << endl;
                                cout << "=================" << endl << endl;
                            }

                            // Bought Legendary Axe
                            if((toBuy == 6) && (player.getCoins() >= 25)){
                                cout << "You bought the Legendary Axe!" << endl;
                                cout << "The most powerful weapon in inventory!" << endl;
                                player.addCoins(-25);
                                player.setWeaponDamage(15);
                                player.setWeaponName("Legendary Axe");
                                quit = true;
                            }
                            else if((toBuy == 6) && (player.getCoins() < 25)){
                                cout << "========================================================" << endl;
                                cout << "Not enough coins!" << endl;
                                cout << "Can't expect to buy such a lavish weapon with no money!!" << endl;
                                cout << "========================================================" << endl << endl;
                            }

                            else if(toBuy == 7){
                                quit = true;
                                break;
                            }

                            //Enter a cheat code for a special weapon
                            else if(toBuy == 8){
                                int entry = 1;
                                while(entry != 0){
                                    cout << "Enter 3-digit Cheat Code (0 to quit): ";
                                    cin >> entry;
                                    cout << endl;

                                    CheatCodes cheatCode(mainCheatCode); //Use of the copy constructor
                                    cheatCode = mainCheatCode; //Use of assignment operator overload
                                    if(cheatCode.check(entry) == true){
                                        cout << "You got the Master Sword!" << endl; //Haha - reference to Legend of Zelda right here
                                        cout << "No one stands a chance against you now." << endl;
                                        player.setWeaponDamage(1000); //One-shot weapon
                                        player.setWeaponName("Master Sword"); //Legendary name
                                        quit = true;
                                        break;
                                    }
                                    else{
                                        cout << "Not a cheat code." << endl;
                                        cout << "Try again." << endl;
                                    }

                                }//end code entry
                                
                            }//end if cheat code

                            else{
                                //Do nothing - essentially ignores bad input
                            }
                        }
                    } 

                    //Leaving the store
                    else if(option_overarcing == 3){
                        break;
                    }

                }// End the while in store loop

                //If the store isn't landing on an entity, then move it slightly down and to the right
                if((map.getCoordinate(player.getCurrentPlayerRow(map)+1, player.getCurrentPlayerCol(map)+1) != "B") && 
                ((map.getCoordinate(player.getCurrentPlayerRow(map)+1, player.getCurrentPlayerCol(map)+1) != "M")))
                    map.setCoordinate(player.getCurrentPlayerRow(map)+1, player.getCurrentPlayerCol(map)+1, "S");
                else //Otherwise, just place it out of harms way, but still accessible
                    map.setCoordinate(4, 11, "S");

            }// End if store tile

            //If player encounters monster
            else if((map.getCoordinate(Player_newRow, Player_newCol) == "M") || 
            (map.getCoordinate(Player_currRow, Player_currCol) == "M") || 
            (map.getCoordinate(Monster_newRow, Monster_newCol) == "P") || 
            (map.getCoordinate(Monster_currRow, Monster_currCol) == "P"))
            {
                combat(map, player, monster, Player_currRow, Player_currCol, Player_newRow, Player_newCol, Monster_currRow, Monster_currCol, Monster_newRow, Monster_newCol);
                return;

            }// End if monster tile 

            //If Player encounters Barrowflex
            else if((map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol) == "P") || 
            (map.getCoordinate(Barrowflex_currRow, Barrowflex_currCol) == "P") || 
            (map.getCoordinate(Player_newRow, Player_newCol) == "B") || 
            (map.getCoordinate(Player_currRow, Player_currCol) == "B"))
            {
                //Just move around the opponent - no infighting
                map.setCoordinate(4, 0, "B");
                Barrowflex_currRow = 4;
                Barrowflex_currCol = 0;

            }// End if player tile   

        } // End if not empty tile

        map.setCoordinate(Player_newRow, Player_newCol, "P");
        map.setCoordinate(Player_currRow, Player_currCol, " ");
        }
        /*************** End Player Move *****************/

        //Displaying stats does not require a turn
        else if(overarcing_option == 2){
            system("clear");
            player.displayStats();

            string nothing;
            cout << "(Enter anything to continue)" << endl;
            cin >> nothing;
        }
        
        //Saving progress
        else if(overarcing_option == 3){
            
            //Not fair if you get to save after the opponent has died
            if(Barrowflex.dead() == true){
                cout << "No saving during the endgame..." << endl;

                string nothing;
                cout << "(Enter anything to coninue)" << endl;
                cin >> nothing;
            }
            
            //If everyone is still alive, then save the data
            else{
                // Create and open a text file
                ofstream SaveFile("save_state.txt");

                /***** Save File Format - Barrowflex alive *****/
                //current person row
                //current person column
                //hp
                //coins
                //weapon name
                //weapon damage
                //armor hp increase
                //current monster row
                //current monster column
                //monster hp
                //monster weapon name
                //monster weapon damage
                //current Barrowflex row
                //current Barrowflex column
                //Barrowflex hp
                //Barrowflex weapon name
                //Barrowflex weapon damage

                // Write to the file
                SaveFile << player.getCurrentPlayerRow(map) << "\n";
                SaveFile << player.getCurrentPlayerCol(map) << "\n";
                SaveFile << player.getHP() << "\n";
                SaveFile << player.getCoins() << "\n";
                SaveFile << player.getWeaponName() << "\n";
                SaveFile << player.getWeaponDamage() << "\n";
                SaveFile << player.getArmorHPIncrease() << "\n";
                SaveFile << monster.getCurrentMonsterRow(map) << "\n";
                SaveFile << monster.getCurrentMonsterCol(map) << "\n";
                SaveFile << monster.getHP() << "\n";
                SaveFile << monster.getWeaponName() << "\n";
                SaveFile << monster.getWeaponDamage() << "\n";
                SaveFile << Barrowflex.getCurrentOpponentRow(map) << "\n";
                SaveFile << Barrowflex.getCurrentOpponentCol(map) << "\n";
                SaveFile << Barrowflex.getHP() << "\n";
                SaveFile << Barrowflex.getWeaponName() << "\n";
                SaveFile << Barrowflex.getWeaponDamage() << "\n";

                // Close the file
                SaveFile.close();
            }
        }

        //Return to the main menu - also main.cpp class
        else if(overarcing_option == 4){
            return;
        }

        else{
            cout << "Try another input" << endl;
        }


        /********** Barrowflex's turn ***************/
        if(Barrowflex.dead() == false && overarcing_option == 1){ //Only moves if not dead and player also moved
            /************************************/
            /**** Encountering Special Tiles ****/
            /************************************/
            
            if(map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol) != " ")
            {
                //Contains coins
                if(map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol) == "C")
                {
                    //Do nothing - the bad guy doesn't get coins
                }

                //Safe tile - interactions are null
                else if(map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol) == "*")
                {
                    //Try to move around the * tile
                    if(((Barrowflex_newRow != Player_newRow) && (Barrowflex_newCol+1 != Player_newCol)) &&
                    ((Barrowflex_newRow != Monster_newRow) && (Barrowflex_newCol+1 != Monster_newCol)) &&
                    (map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol+1) != "S") )
                        Barrowflex_newCol += 1;
                    else{ //Otherwise, don't move at all
                        Barrowflex_newCol = Barrowflex_currCol;
                        Barrowflex_newRow = Barrowflex_newRow;
                    }
                }

                else if(map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol) == "S")
                {
                    //Don't want the opp to steal the store
                    if(((Barrowflex_newRow == Player_newRow) && (Barrowflex_newCol+1 != Player_newCol)) &&
                    ((Barrowflex_newRow == Monster_newRow) && (Barrowflex_newCol+1 != Monster_newCol)) &&
                    (map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol+1) != "*") )
                        Barrowflex_newCol += 1;
                    else{
                        Barrowflex_newCol = Barrowflex_currCol;
                        Barrowflex_newRow = Barrowflex_newRow;
                    }
                        
                }// End if store tile

                //If Barrowflex encounters monster
                else if((map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol) == "M") || 
                (map.getCoordinate(Barrowflex_currRow, Barrowflex_currCol) == "M") || 
                (map.getCoordinate(Monster_newRow, Monster_newCol) == "B") || 
                (map.getCoordinate(Monster_currRow, Monster_currCol) == "B"))
                {
                    combat(map, Barrowflex, monster, Barrowflex_currRow, Barrowflex_currCol, Barrowflex_newRow, Barrowflex_newCol, Monster_currRow, Monster_currCol, Monster_newRow, Monster_newCol);
                    if(Barrowflex.dead() == true){ //If Barrowflex has died, eliminate all trace of him
                            Barrowflex_currRow = 0;
                            Barrowflex_currCol = 11;
                            Barrowflex.setHP(-10);
                            map.setCoordinate(Barrowflex_currRow, Barrowflex_currCol, " ");
                            continue;
                        }

                }// End if monster tile 

                //If Barrowflex encounters player
                else if((map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol) == "P") || 
                (map.getCoordinate(Barrowflex_currRow, Barrowflex_currCol) == "P") || 
                (map.getCoordinate(Player_newRow, Player_newCol) == "B") || 
                (map.getCoordinate(Player_currRow, Player_currCol) == "B"))
                {
                    Barrowflex_newRow = 4;
                    Barrowflex_newCol = 0;

                }// End if player tile            

            } // End if not empty tile
            
            //If the opp has not moved, then don't really do anything
            if((Barrowflex_currCol == Barrowflex_newCol) && (Barrowflex_currRow == Barrowflex_newRow)){
                map.setCoordinate(Barrowflex_newRow, Barrowflex_newCol, "B");
            }
            else{
                //Otherwise,  assign the new tile with "B" and clear out the old tile
                map.setCoordinate(Barrowflex_newRow, Barrowflex_newCol, "B");
                map.setCoordinate(Barrowflex_currRow, Barrowflex_currCol, " ");
            }

        }//end if Barrowflex not dead

        /********** Monster's Move ***********/

        if(overarcing_option == 1){ //Monster only moves if the player also moved

            /************************************/
            /**** Encountering Special Tiles ****/
            /************************************/
            
            if(map.getCoordinate(Monster_newRow, Monster_newCol) != " ")
            {
                //Contains coins
                if(map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol) == "C")
                {
                    //Do nothing - the monster doesn't get coins
                }

                //Safe tile - interactions are null
                else if(map.getCoordinate(Monster_newRow, Monster_newCol) == "*")
                {
                    //Do nothing - the monster just doesn't come to this square
                    if(((Monster_newRow == Player_newRow) && (Monster_newCol+1 != Player_newCol)) &&
                    ((Monster_newRow == Barrowflex_newRow) && (Monster_newCol+1 != Barrowflex_newCol)) &&
                    (map.getCoordinate(Monster_newRow, Monster_newCol+1) != "S") )
                        Monster_newCol += 1;
                    else{
                        Monster_newCol = Monster_currCol;
                        Monster_newRow = Monster_newRow;
                    }
                }

                else if(map.getCoordinate(Monster_newRow, Monster_newCol) == "S")
                {
                    //Don't want the monster to steal the store
                    if(((Monster_newRow != Player_newRow) && (Monster_newCol+1 != Player_newCol)) &&
                    ((Monster_newRow != Barrowflex_newRow) && (Monster_newCol+1 != Barrowflex_newCol)) &&
                    (map.getCoordinate(Monster_newRow, Monster_newCol+1) != "*") )
                        Monster_newCol += 1;
                    else{
                        Monster_newCol = Monster_currCol;
                        Monster_newRow = Monster_newRow;
                    }
                        
                }// End if store tile

                //Combat when the opp and monster encounter each other
                else if((map.getCoordinate(Monster_newRow, Monster_newCol) == "B") || 
                (map.getCoordinate(Monster_currRow, Monster_currCol) == "B") || 
                (map.getCoordinate(Barrowflex_newRow, Barrowflex_newCol) == "M") || 
                (map.getCoordinate(Barrowflex_currRow, Barrowflex_currCol) == "M"))
                {
                    combat(map, Barrowflex, monster, Barrowflex_currRow, Barrowflex_currCol, Barrowflex_newRow, Barrowflex_newCol, Monster_currRow, Monster_currCol, Monster_newRow, Monster_newCol);
                    if(Barrowflex.dead() == true){
                            Barrowflex_currRow = 0;
                            Barrowflex_currCol = 11;
                            Barrowflex.setHP(-10);
                            map.setCoordinate(Barrowflex_currRow, Barrowflex_currCol, " ");
                            continue;
                        }

                }// End if opponent tile 

                //Play encounters monster - combat ensues
                else if((map.getCoordinate(Monster_currRow, Monster_currCol) == "P") || 
                    (map.getCoordinate(Monster_newRow, Monster_newCol) == "P")  ||
                    (map.getCoordinate(Player_newRow, Player_newCol) == "M") || 
                    (map.getCoordinate(Player_currRow, Player_currCol) == "M"))
                    {
                        combat(map, player, monster, Player_currRow, Player_currCol, Player_newRow, Player_newCol, Monster_currRow, Monster_currCol, Monster_newRow, Monster_newCol);
                        return;

                    }// End if monster tile 

            } // End if not empty tile

            //Only change the tiles if the monster actually moved
            if((Monster_currCol == Monster_newCol) && (Monster_currRow == Monster_newRow)){
                map.setCoordinate(Monster_newRow, Monster_newCol, "M");
            }
            else{
                map.setCoordinate(Monster_newRow, Monster_newCol, "M");
                map.setCoordinate(Monster_currRow, Monster_currCol, " ");
            }

        }//end if overarcing option is one
    }

}//end PlayGame


//===================================================================================================================//
//===================================================================================================================//


/*********  Player vs. Monster combat *********/
void NewGame::combat(Board& map, Player& player, Monster& monster, 
    int& currRow, int& currCol, int& newRow, int& newCol, int& currRow2, int& currCol2, int& newRow2, int& newCol2)
{
    system("clear");
    // You encountered the Monster!!
    cout << "You encountered the monster!!" << endl;
    delay(1000);

    while(monster.getHP() > 0 && player.getHP() > 0)
    {
        cout << "The Monster attacks with: ";
        delay(1000);

        //Random attack type
        srand(time(0));
        int attack = rand()%3+1;
        string attack_type;
        if(attack == 1)
            attack_type = "claws";
        else if(attack == 2)
            attack_type = "teeth";
        else
            attack_type = "fire";

        //Somewhat random damage
        int num_damage = monster.getWeaponDamage() - (rand()%5);
        cout << attack_type << " -> " << num_damage << " damage";
        player.setHP(player.getHP() - num_damage); 
        cout << "     (Player HP: " << player.getHP() << ")" << endl;
        delay(1000);
        if(player.getHP() <= 0)
            break;

        cout << "You strike back with: " << player.getWeaponName() << " -> " << player.getWeaponDamage() << " damage";
        monster.setHP(monster.getHP() - player.getWeaponDamage());
        cout << "     (Monster HP: " << monster.getHP() << ")" << endl;
        delay(1000);
        
    }

    system("clear");
    //Monster wins
    if(monster.getHP() > player.getHP()){
        cout << "The monster has defeated you!" << endl;
        cout << "You have lost the game as well as the glory that comes with" << endl;
        cout << "the title \"The Final Hunter\"" << endl;

        string nothing;
        cout << "(Enter anything to continue)" << endl;
        cin >> nothing;
        system("clear");

        return;
    }

    if(player.getHP() > monster.getHP()){
        cout << "You have defeated the very last of the infamous monsters!!" << endl;
        cout << "You have earned the title \"The Final Hunter\"!" << endl;
        cout << "You have won the game." << endl << endl;

        string nothing;
        cout << "(Enter anything to continue)" << endl;
        cin >> nothing;
        system("clear");

        return;
    }
}

//===================================================================================================================//
//===================================================================================================================//

/*********  Barrowflex vs. Monster combat *********/
void NewGame::combat(Board& map, Opponent& Barrowflex, Monster& monster, int& currRow, int& currCol, int& newRow, int& newCol, int& currRow2, int& currCol2, int& newRow2, int& newCol2)
{
    system("clear");
    // Barrowflex encountered the Monster!!
    cout << "Barrowflex encountered the monster!!" << endl;
    cout << "Battle ensuing..." << endl;

    while(monster.getHP() > 0 && Barrowflex.getHP() > 0)
    {
        //Somewhat random damage on each side
        srand(time(0));
        monster.setHP(monster.getHP() - (Barrowflex.getWeaponDamage() - (rand()%6+1))); //Barrowflex's weapon does even less damage
        Barrowflex.setHP(Barrowflex.getHP() - (monster.getWeaponDamage() - (rand()%5+1)));
    }

    delay(3000);
    system("clear");
    //Monster wins
    if(monster.getHP() > Barrowflex.getHP()){
        cout << "The monster has defeated Barrowflex!" << endl;
        cout << "The born and raised hunter has fallen at the hand" << endl;
        cout << "of this foul beast." << endl;
        delay(500);
        cout << "And now, it is coming for you...";
        map.setCoordinate(newRow2, newCol2, " ");
        map.setCoordinate(newRow, newCol, " ");
        map.setCoordinate(currRow, currCol, " ");
        map.setCoordinate(currRow2, currCol2, "M");
        Barrowflex.setHP(-100); //Reaffirm Barrowflex's death
        monster.setHP(75); //Restore monster's health
        

        cout << "You have now entered the endgame!" << endl;
        cout << "(No saving beyond this point)" << endl;

        string nothing;
        cout << "(Enter anything to continue)" << endl;
        cin >> nothing;
        system("clear");

        //return;
    }

    if(Barrowflex.getHP() > monster.getHP()){
        cout << "Barrowflex has defeated the monster!!" << endl;
        cout << "The born and raised hunter has defeated the last of" << endl;
        cout << "the monsters! He has earned the title \"The Final Hunter\"" << endl;
        cout << "You have unfortunately lost..." << endl;

        string nothing;
        cout << "(Enter anything to continue)" << endl;
        cin >> nothing;
        system("clear");

        //return;
    }
}

//===================================================================================================================//
//===================================================================================================================//

//Delay function used for creating suspense
void NewGame::delay(int milliseconds) {
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}




