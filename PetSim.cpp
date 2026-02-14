#include "PetSim.h"
#include <iostream>
#include <limits>

using std::cin;
using std::cout;
using std::endl;

static int ClampInt(int value, int low, int high)
{
    if (value < low)
    {
        return low;
    }
    if (value > high)
    {
        return high;
    }
    return value;
}

static std::string MakeBar(int value, int maxValue = 100, int width = 20)
{
    value = ClampInt(value, 0, maxValue);
    int filled = (value * width) / maxValue;

    std::string bar = "[";
    for (int i = 0; i < width; i++)
    {
        bar += (i < filled) ? "#" : "-";
    }
    bar += "]";
    return bar;
}

PetSim::PetSim(const std::string& name, int hunger, int boredom)
{
    isAlive = true;

    SetName(name);
    SetHungerLevel(hunger);
    SetBoredomLevel(boredom);

    cout << "----------------------------------------" << endl;
    cout << "A new pet has been created!" << endl;
    cout << "Name: " << GetName() << endl;
    cout << "Initial stats:" << endl;
    DisplayPetBehavior();
    cout << "----------------------------------------" << endl;

    if (GetHungerLevel() >= 100)
    {
        isAlive = false;
        cout << endl;
        cout << GetName() << " has starved... (Hunger reached 100)" << endl;
        cout << "GAME OVER." << endl;
    }
}

void PetSim::SetHungerLevel(int hunger)
{
    hungerLevel = ClampInt(hunger, 0, 100);

    if (isAlive && hungerLevel >= 100)
    {
        isAlive = false;
        cout << endl;
        cout << GetName() << " has starved... (Hunger reached 100)" << endl;
        cout << "GAME OVER." << endl;
    }
}

void PetSim::SetBoredomLevel(int boredom)
{
    boredomLevel = ClampInt(boredom, 0, 100);
}

void PetSim::SetName(const std::string& name)
{
    if (name.empty())
    {
        this->name = "Pet";
    }
    else
    {
        this->name = name;
    }
}

int PetSim::GetHungerLevel() const
{
    return hungerLevel;
}

int PetSim::GetBoredomLevel() const
{
    return boredomLevel;
}

std::string PetSim::GetName() const
{
    return name;
}

bool PetSim::IsAlive() const
{
    return isAlive;
}

int PetSim::PetMood() const
{
    return (GetHungerLevel() + GetBoredomLevel()) / 2;
}



void PetSim::PassTime(int time)
{
    if (!isAlive)
    {
        return;
    }

    int safeTime = time;
    if (safeTime < 0)
    {
        safeTime = 0;
    }

    SetHungerLevel(GetHungerLevel() + safeTime);
    SetBoredomLevel(GetBoredomLevel() + safeTime);
}

void PetSim::DisplayPetBehavior() const
{
    cout << endl;

    if (!isAlive)
    {
        cout << "        /\\_/\\        " << endl;
        cout << "       ( x.x )       " << endl;
        cout << "       /  -  \\       " << endl;
        cout << "      /       \\      " << endl;
        cout << "         R.I.P       " << endl;
        cout << endl;
        return;
    }

    int mood = PetMood();

    if (mood < 20)
    {
        cout << "        /\\_/\\        " << endl;
        cout << "       ( ^.^ )       " << endl;
        cout << "      *purr purr*    " << endl;
    }
    else if (mood < 45)
    {
        cout << "        /\\_/\\        " << endl;
        cout << "       ( -.- )       " << endl;
        cout << "        meow...      " << endl;
    }
    else if (mood <= 70)
    {
        cout << "        /\\_/\\        " << endl;
        cout << "       ( >.< )       " << endl;
        cout << "       mrrrrow!      " << endl;
    }
    else
    {
        cout << "        /\\_/\\        " << endl;
        cout << "       ( 0_0 )       " << endl;
        cout << "        HISSS!!      " << endl;
    }

    int hunger = GetHungerLevel();
    int boredom = GetBoredomLevel();

    int health = 100 - ((hunger + boredom) / 2);
    health = ClampInt(health, 0, 100);

    auto makeBar = [&](int value, int maxValue = 100, int width = 20)
    {
        value = ClampInt(value, 0, maxValue);
        int filled = (value * width) / maxValue;

        std::string bar = "[";
        for (int i = 0; i < width; i++)
        {
            bar += (i < filled) ? "#" : "-";
        }
        bar += "]";
        return bar;
    };

    cout << endl;
    cout << "Health : " << makeBar(health)  << " " << health  << "/100" << endl;
    cout << "Hunger : " << makeBar(hunger)  << " " << hunger  << "/100" << endl;
    cout << "Bored  : " << makeBar(boredom) << " " << boredom << "/100" << endl;

    cout << endl;
    cout << "Hunger Level:  " << hunger << endl;
    cout << "Boredom Level: " << boredom << endl;
}




void PetSim::Talk()
{
    if (!isAlive)
    {
        cout << "Your pet is no longer alive..." << endl;
        return;
    }

    int mood = PetMood();

    cout << endl;
    cout << GetName() << " says: ";

    if (mood < 20)
    {
        cout << "I'm happy!" << endl;
    }
    else if (mood < 45)
    {
        cout << "I'm okay." << endl;
    }
    else if (mood <= 80)
    {
        cout << "I'm frustrated..." << endl;
    }
    else
    {
        cout << "I'm MAD!" << endl;
    }

    DisplayPetBehavior();
    PassTime();
}

void PetSim::FeedPet(int amount)
{
    if (!isAlive)
    {
        cout << "You can't feed your pet anymore..." << endl;
        return;
    }

    int foodAmount = ClampInt(amount, 0, 4);

    cout << endl;
    cout << "You fed " << GetName() << " (food: " << foodAmount << ")." << endl;

    int newHunger = GetHungerLevel() - foodAmount;
    if (newHunger < 0)
    {
        newHunger = 0;
    }
    SetHungerLevel(newHunger);

    DisplayPetBehavior();
    PassTime();
}

void PetSim::Play(int amount)
{
    if (!isAlive)
    {
        cout << "You can't play with your pet anymore..." << endl;
        return;
    }

    int funAmount = ClampInt(amount, 0, 4);

    cout << endl;
    cout << "You played with " << GetName() << " (fun: " << funAmount << ")." << endl;

    int newBoredom = GetBoredomLevel() - funAmount;
    if (newBoredom < 0)
    {
        newBoredom = 0;
    }
    SetBoredomLevel(newBoredom);

    DisplayPetBehavior();
    PassTime();
}

void PetSim::Menu()
{
    enum MenuChoice
    {
        Listen = 1,
        Feed = 2,
        PlayWithPet = 3,
        Quit = 4
    };

    bool keepRunning = true;

    while (keepRunning && isAlive)
    {
        cout << endl;
        cout << "========== PetSim Menu ==========" << endl;
        cout << "1) Listen to " << GetName() << endl;
        cout << "2) Feed " << GetName() << endl;
        cout << "3) Play with " << GetName() << endl;
        cout << "4) Quit" << endl;
        cout << "Choose an option (1-4): ";

        int userChoice = 0;
        cin >> userChoice;

        if (!cin)
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number from 1 to 4." << endl;
            continue;
        }

        switch (static_cast<MenuChoice>(userChoice))
        {
        case Listen:
            Talk();
            break;

        case Feed:
        {
            cout << "How much food? (0-4): ";
            int amount = 4;
            cin >> amount;

            if (!cin)
            {
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                cout << "Invalid input. Feeding default amount (4)." << endl;
                amount = 4;
            }

            FeedPet(amount);
            break;
        }

        case PlayWithPet:
        {
            cout << "How much fun? (0-4): ";
            int amount = 4;
            cin >> amount;

            if (!cin)
            {
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                cout << "Invalid input. Playing default amount (4)." << endl;
                amount = 4;
            }

            Play(amount);
            break;
        }

        case Quit:
            cout << "Goodbye! Thanks for taking care of " << GetName() << "." << endl;
            keepRunning = false;
            break;

        default:
            cout << "Please enter a valid choice (1-4)." << endl;
            break;
        }
    }

    if (!isAlive)
    {
        cout << endl;
        cout << "The game has ended because your pet died." << endl;
    }
}
