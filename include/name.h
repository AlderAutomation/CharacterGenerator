// Matthew Heltman 
// Jun 09 2024

// Name Generator

 /*
 this app to make new names using logic 
 constanents broken up by vowels 
 first letter capitalized
 4-10 characters long 
 a-z, sh, th, ch, gh, oo, ie, cei
 */

#pragma once

#include<string>

class NameGen{
    public:
        std::string name;
        std::string generate();
};