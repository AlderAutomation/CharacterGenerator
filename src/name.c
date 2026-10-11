#include <iostream> 
#include <fstream>

#include "name.h"


std::string NameGen::generate() {
    Dice nameDie(19948); 
    std::string randoName = " ";

    std::ifstream namesFile;
    namesFile.open("names.txt");

    int randoSelection = nameDie.roll();

    if (namesFile) {
        for ( int i = 0 ; i < randoSelection ; i++ ) {
            namesFile >> randoName; 
            // std::cout << randoName << std::endl; 
            if ( i == randoSelection ) {
                break;
            }
        }
    }

    return randoName;
}