//Josiah Brown
//Last Updated: 7:38pm 03/06/2025
//Funtions for Menu class

#include <iostream>

#include "menu.h"

using namespace std;

//Display the options available
void Menu::showOptions(){
    cout << "1 Move" << endl;
    cout << "2 Display Stats" << endl;
    cout << "3 Save progress" << endl;
    cout << "4 Quit (Unsaved progress will be lost)" << endl;
}