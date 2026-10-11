#include<stdio.h>
#include<fstream>
#include<cctype>

#include "name.h"


// Prototypes
void printStats(std::string name, int vitality, int strength, int agility, 
                int charisma, int intellegence, int wisdom);
std::string setName();
bool saveOrReroll(std::string name, int vitality, int strength, int agility, 
                int charisma, int intellegence, int wisdom);
void saveCharacterToFile(std::string name, int vitality, int strength, int agility, 
                int charisma, int intellegence, int wisdom);
void clearScreen();


// TODO setup a stat min / max amount so that dont get all six stats maxed or min'd
// TODO point to the actuall dice class so i dont have to update both. 
// TODO make a central repo for all my "modules" chargen and Dice 
// TODO refactor Name class to match dice code quality


int main() {

    clearScreen();

    Dice charGenDie(16);
    charGenDie.setMinVal(8);

    bool isCreating = true; 

    while (isCreating) {
    
        std::string name = setName();

        int vitality = charGenDie.roll();
        int strength = charGenDie.roll();
        int agility = charGenDie.roll();
        int charisma = charGenDie.roll();
        int intellegence = charGenDie.roll();
        int wisdom = charGenDie.roll();

        printStats(name, vitality, strength, agility, charisma, intellegence, wisdom);

        isCreating = saveOrReroll(name, vitality, strength, agility, charisma, intellegence, wisdom);
    }


    return 0; 
}


void printStats (std::string name, int vitality, int strength, int agility, 
                int charisma, int intellegence, int wisdom) {
    std::cout << "Hello " << name << "." << std::endl;
    std::cout << "Here are your current stats: \n\n"
        << "Vitality: " << vitality << "\n"
        << "Strength: " << strength << "\n"
        << "Agility: " << agility << "\n"
        << "Charisma: " << charisma << "\n"
        << "Intellegence: " << intellegence << "\n"
        << "Wisdom: " << wisdom << "\n";
}


std::string setName() {
    NameGen ng;

    char nameingChoice;
    std::string name;
    bool naming = true;

    std::cout << "Welcome Player! ";

    while (naming) {
        std::cout << "Would you like to (C)hoose a name or be (G)iven one?: \n";
        std::cin >> nameingChoice;
        nameingChoice = toupper(nameingChoice);
        clearScreen();

        if (nameingChoice == 'C' ){
            std::cout << "That is probably a wise choice." <<
                        " Very well please provide to me your name: \n";
            std::cin >> name;
            naming = false;
        } else if (nameingChoice == 'G') {
            name = ng.generate();
            std::cout << "Excellent choice! Behold I will call you: " 
                      << name << "!\n" << std::endl;
            naming = false;
        } else {
            std::cout << "Please only choose C or G on your keyboard in order to proceed. \n";
            name = "NoName";
        }
    }

    return name;
}


bool saveOrReroll(std::string name, int vitality, int strength, int agility, 
                int charisma, int intellegence, int wisdom)
{
    char input = 'A';
    bool isSaving = true; 

    while (isSaving) {
        std::cout << "\nWould you like me to (S)ave this information to parchment? Or would you like to (R)etry this process? ";
        std::cin >> input; 
        input = toupper(input);

        if ( input == 'S' ){
            clearScreen();
            std::cout << "We will save! Good luck Adventurer " << name << "!";
            saveCharacterToFile(name, vitality, strength, agility, charisma, intellegence, wisdom);
            isSaving = false; 
            return false; 
        } else if ( input == 'R' ) {
            clearScreen(); 
            std::cout << "We will try again! "; 
            isSaving = false; 
            return true;
        } else {
            std::cout << "Please only choose S or R on your keyboard in order to proceed. \n";
            isSaving = true; 
        }
    }

    return isSaving; 
}


void saveCharacterToFile(std::string name, int vitality, int strength, int agility, 
                int charisma, int intellegence, int wisdom)
{
    std::ofstream outputFile;
    std::string saveFileName = "/home/picard/Nextcloud/Downloads/" + name + ".txt";

    outputFile.open(saveFileName);

    if (!outputFile) {
        std::cout << "There was an error opening the file to save your Character" << std::endl;
    }

    outputFile << "Name: " << name << std::endl; 
    outputFile << "Vitality: " << vitality << std::endl; 
    outputFile << "Strength: " << strength << std::endl; 
    outputFile << "Agility: " << agility << std::endl;
    outputFile << "Charisma: " << charisma << std::endl; 
    outputFile << "Intelligence: " << intellegence << std::endl;
    outputFile << "Wisdom: " << wisdom  << std::endl; 
}


void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #elif __linux__
        system("clear");
    #endif
}