/*******************************************************
 * File: main.cpp
 * Author: Brandon Nguyen
 * Purpose: Runs the PetSim game with minimal code.
 *******************************************************/

#include "PetSim.h"
#include <iostream>
#include <limits>

int main()
{
    std::string name;
    int hunger = 0;
    int boredom = 0;

    std::cout << "Enter your pet's name: ";
    std::getline(std::cin, name);

    std::cout << "Enter starting hunger (0-100, recommend 0): ";
    std::cin >> hunger;
    if (!std::cin)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        hunger = 0;
    }

    std::cout << "Enter starting boredom (0-100, recommend 0): ";
    std::cin >> boredom;
    if (!std::cin)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        boredom = 0;
    }

    PetSim pet(name, hunger, boredom);
    pet.Menu();

    return 0;
}
