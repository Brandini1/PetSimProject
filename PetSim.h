/*******************************************************
 * File: PetSim.h
 * Author: Brandon Nguyen
 * Purpose: Defines the PetSim class for a simple virtual
 *          pet game where the player can listen to, feed,
 *          or play with the pet to manage hunger/boredom.
 *******************************************************/

#ifndef PETSIM_H
#define PETSIM_H

#include <string>

class PetSim
{
private:
    int hungerLevel;
    int boredomLevel;
    std::string name;

    bool isAlive;

    int PetMood() const;
    void PassTime(int time = 1);

public:
    PetSim(const std::string& name, int hunger, int boredom);

    void SetHungerLevel(int hunger);
    void SetBoredomLevel(int boredom);
    void SetName(const std::string& name);

    int GetHungerLevel() const;
    int GetBoredomLevel() const;
    std::string GetName() const;

    bool IsAlive() const;

    void Talk();
    void FeedPet(int amount = 4);
    void Play(int amount = 4);

    void DisplayPetBehavior() const;
    void Menu();
};

#endif
