//Josiah Brown
//Last Updated: 10:59am 03/17/2025
//main class for my program - this is home page for the program

//NOTE TO GRADER: Grader's key is at the bottom of this file. It points out where each
// requirement is met within the code!

//A bunch of stuff included because I might use them
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <string>
#include <cctype>

//Including New Game class
#include "newgame.h"

using namespace std;

int main() 
{
    //NOTE TO THE PROGRAMMER: all the coordinates will be refered to in the comments in the 
    //fasion of (row, column). There are 5 rows and 12 columns.
    //This applies to all the .cpp and .h files for the program

    //Variables
    int start_option = 0;
    
    while(start_option != 6){
        system("clear");
        //Begin action
        cout << "==============================" << endl;
        cout << "      The Final Hunter!       " << endl;
        cout << "==============================" << endl;
        cout << "Menu: " << endl;
        cout << "1 New Game" << endl;
        cout << "2 Load Game" << endl;
        cout << "3 Rules" << endl;
        cout << "4 View Board" << endl;
        cout << "5 About the author" << endl;
        cout << "6 Quit" << endl;
        cout << "Enter an option (as an integer): ";

        cin >> start_option;
        //Check for bad input
        if (cin.fail())
        {
            cout << "ERROR -- You did not enter an integer";

            // get rid of failure state
            cin.clear(); 

            // discard 'bad' character(s) 
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        //If the user wants to start a new game
        if(start_option == 1){
            NewGame newGame;
            newGame.PlayGame(0); //0 -> new game
        }

        //User wants to load in a previously saved game
        else if(start_option == 2){
            NewGame loadGame;
            loadGame.PlayGame(1); //1 -> load game
        }

        //User wants to see the rules
        else if(start_option == 3){
            system("clear");

            string line;

            // Open the file for reading
            std::ifstream MyFile("Rules.txt"); //Open rules file

            // Read from the file line by line
            if (MyFile.is_open()) {

                //Print the rules line by line
                while (getline(MyFile, line)) 
                {
                    cout << line << '\n'; 
                }

                MyFile.close();

            } 
            
            else 
            {
                cerr << "Unable to open file";
            }

            string nothing;
            cout << "(Enter anything to continue)" << endl;
            cin >> nothing;

        }

        //Display the beginning board for the game
        else if(start_option == 4){
            system("clear");
            string line;

            // Open the file for reading
            std::ifstream MyFile("Example Board.txt");

            // Read from the file line by line
            if (MyFile.is_open()) {

                while (getline(MyFile, line)) 
                {
                    cout << line << '\n';
                }

                MyFile.close();

            } 
            
            else 
            {
                cerr << "Unable to open file";
            }

            string nothing;
            cout << "(Enter anything to continue)" << endl;
            cin >> nothing;
        }

        //Info about the game -> credits
        else if(start_option == 5){
            system("clear");

            cout << "Title: \"The Final Hunter!\"" << endl;
            cout << "Creator: Josiah Brown" << endl;
            cout << "Programming Language: C++" << endl;
            cout << "Hours Spent: Too Many... *sigh*" << endl;
            cout << "Comments from the author:" << endl;
            cout << "   I enjoyed making this game very much. It took a lot" << endl;
            cout << "of time, but I enjoyed thinking through all the various " << endl;
            cout << "elements. I hope you have as much fun playing this as I" << endl;
            cout << "had making it!" << endl;

            string nothing;
            cout << "(Enter anything to continue)" << endl;
            cin >> nothing;
        }

        //Leave the game
        else if(start_option == 6){
            system("clear");
            cout << "Game Exited" << endl;
            return 0;
        }

        //Catch bad input
        else{
            system("clear");
            cout << "Input not recognized" << endl;

            string nothing;
            cout << "(Enter anything to continue)" << endl;
            cin >> nothing;
        }

    }//end while loop

    return 0;
}

/*********** GRADER'S KEY ***************/
/*
You must use at least 1 Vector
    - newgame.cpp -> line 98

You must use at least 1 Array
    - board.h -> line 17
    
You must use at least 2 if statments
    - newgame.cpp -> line 43
    - player.cpp -> line 50

You must use at least 2 loops (for, while, do...while etc.)
    - newgame.cpp -> line 103
    - newgame.cpp -> line 202

You are NOT allowed to use the ternary operator (: ?)
    - No ternary operator used
    - Didn't use AI so didn't need to worry about it

You must use at least 2 Classes, each with 2 member variables and 3 member functions 
    - player.h -> 4 member variables, 18 member functions
    - opponent.h -> 3 member variables, 10 member functions
    
At least one class must use dynamic allocation with a pointer member variable and include a copy constructor and assignment operator.
    - cheatcodes.cpp -> line 13 and cheatcodes.h -> line 15 (dynamic allocation with a pointer member variable)
    - cheatcodes.cpp -> line 18 (copy constructor)
    - cheatcodes.cpp -> line 35 (assignment operator)

Each class must have its own header (.h) an implementation file (.cpp), along with a main.cpp file from which the program is run.
    - Each .cpp file has its own .h file (except for main.cpp)

You must include at least one cheat code
    - cheatcodes.h
    - cheatcodes.cpp
    - newgame.cpp -> lines 25, 728-750

*/


/*********** PROGRAMMER'S LOG ***************/

// 12:13am 03/07/2025
// I am working on getting the player, monster, and opponent to interact correctly 
// Right now, if the B and M overlap, one disappears causing a segmentation error because
// then the program is looking for the coordinates of something that does not exist
//To-Do:
//Correct the interactions
//Figure out how to load progress from the save_state.txt file
//Idk what else..
//I will work on this tomorrow


//10:40pm 03/09/2025
//Today I moved the entire "move" function from monster, opponent, and player to the "NewGame" function
//Still getting a segmentation error every now and then
//Sometimes I get an infinite loop
//Sometimes it says the monster defeated Barrowflex, but then leaves the program
//Trying to make it so that whenever B and M overlap, the segementation error does not occur and 
//they interact the correct way. 
//Additionally, I need to make it so that the program carries on as-is if Barrowflex is defeated
//To-Do:
//Correct the segmentation error
//Get the program to carry on correctly if Barrowflex is defeated
//Figure out how to load progress from the save_state.txt file


//2:38pm 03/10/2025
//Today I corrected all the interaction errors including when the opponent and monster encounter a store or safe tile
//Also, I corrected what happens when the monster defeats the opponenet, and the game now continues to carry on
//I think I fixed all the segmentation errors
//Overall, very successful day today!!
//To-Do:
//Balance gameplay to where the player has a shot at winning
    //Maybe make Barrowflex chase the monster slower
    //Make the monster do less damage to the player
//Figure out how to load progress from the save_state.txt file
//Meet all the requirements!! (Dynamically allocated memory, vectors, etc.)
//Test, test, test! Mess things up and look for errors -> make it dummy-proof


//7:24pm 03/11/2025
//Today I corrected (I think) all the segmentation errors (I apparently still had some).
//Additionally, I have completed all of the save/load save_state stuff, so now you can save and load the 
//data with ease
//I also corrected several problems I was not even aware I had until I ran across them including duplicating
//monsters etc.
//To-Do:
//Balance gameplay to where the player has a shot at winning
    //Maybe make Barrowflex chase the monster slower
    //Make the monster do less damage to the player
//Meet all the requirements!! (Dynamically allocated memory, etc.)
    //Handle bad input
    //Cheat code
    //At least one class must use dynamic allocation with a pointer member 
        //variable and include a copy constructor and assignment operator.
//Fix map and rules to display cleaner
//Test, test, test! Mess things up and look for errors -> make it dummy-proof


//8:11pm 03/12/2025
//I added in a cheat codes class that uses dynamically allocated memory with a pointer member
//variable. It includes a copy constructor as well as an assignment operator.
//Now the user has the option to enter a cheat code in the menu for buying a weapon and if
//they enter the correct cheat code then they get a one-shot weapon.
//I also fixed the .txt files for the rules and board, so those look much better now
//For some reason it keeps cutting back to the main menu, so I need to fix that as well.
//To-Do:
//Balance gameplay to where the player has a shot at winning
    //Maybe make Barrowflex chase the monster slower
    //Make the monster do less damage to the player
//Fix the glitch where it cuts to the main menu after the monster encounters Barrowflex
//Handle bad input
//Test, test, test! Mess things up and look for errors -> make it dummy-proof


//4:54pm 03/13/2025
//I balanced the gameplay so that Barrowflex both chases the monster more slowly and the player has a
//larger HP at the beginning of the game.
//The glitch where it cuts to the main menu after the monster encounters Barrowflex 
//is (I think) gone. 
//I changed some stuff and it isn't happening now, so I think I fixed it although I am not sure
// what was causing it.
//I also handled all the bad input so that even if the user enters something like a ';' instead of a number, 
//it will not crash out like it was doing beforehand.
//Now, I need to test everything, comment everything, test everything again, and finish up with a 
// grader's key that will show Professor Stanley where all the requirements are met within the 
// code so that he does not have to sort through this monstrocity.
//To-Do:
//Comment everything
//Test, test, test!


//12:23pm 03/15/2025
//I simplified my code by 1000 lines by passing an int into the NewGame::playGame() function
//If the passed int is 0, then it is a new game; otherwise, load in the data from the save file.
//This eliminated the need for a separate load-game function.
//I also went through and commented everything today, so I think that it should be fairly simple to follow now.
//I also tested extensively and have not run into any errors/glitches/segmentation faults. I think that it is pretty much
//dummy-proof at this point.
//To-Do:
//Test more!
//Put in grader's key to point out where each requirement is met within the program (Class_name.fileExtension; line xxx)


//4:32pm 03/16/2025
//Today I made several very small changes to the game just to make it more enjoyable and balanced the 
//gameplay a bit more. Additionally, I entered the grader's key to save Professor Stanley some work when 
//looking for functional requirements.
//I also tested the game several more times looking for errors and/or glitches. I didn't stumble on any so 
//I think we are good to submit.
//To-do:
//Test more.