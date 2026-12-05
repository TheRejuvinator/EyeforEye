#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>   // rand(), srand()
#include <vector>    // list of names
#include <ctime>     // time() for seeding rand
#include "headers/game.hpp"   // Fighter, enums, and game function declarations
using namespace std;

//fixed value to detect max
const int maxvalue = 20;

namespace Fighter_API {

Fighter Character_creation(){
    // No save file: custom character creation, then save it
    string name;
    int health, strength, durability;
    Dialog("No save file found. Create a new character:", 10, false, true);
    Dialog("Name: ", 10, false, false);
    cin >> name;
    if (name.size() > 32){
        Dialog("Name too long (max 32 characters). Using default.", 0, false, true);
        name = "Fighter";
    }

    for (char &c : name){
        if (!isalnum(static_cast<unsigned char>(c))) c = '_';
    }
    int total = 0;
    
    while (true){
        health = ReadInt("Health (1-10): ");
        strength = ReadInt("Strength (1-10): ");
        durability = ReadInt("Durability (1-10): ");
        total = health + strength + durability;
        if(total > maxvalue){
            Dialog("too many points assigned, Try again.", 10, true, true);
            continue;
        }
        break;
    }
    return Fighter(name, health, strength, durability);
}

// Picks a random fighter: first name and last name drawn from a combined
// pool built from BOTH Json/Names.json and Json/Names_Modded.json,
// plus random stats.
Fighter Generate_Fighter(){
    // Seed the random number generator once
    static bool seeded = false;
    if (!seeded){
        srand(time(nullptr));
        seeded = true;
    }

    // Merge the names from both files so any fighter can get a
    // first name and a last name from either list.
    vector<string> first_names, last_names;
    ReadNames("Json/Names.json", first_names, last_names);
    ReadNames("Json/Names_Modded.json", first_names, last_names);

    // If the files were missing or empty, fall back to default names
    if (first_names.empty())
        first_names.push_back("Mysterious");
    if (last_names.empty())
        last_names.push_back("Stranger");

    string name = first_names[rand() % first_names.size()] + " " +
                   last_names[rand() % last_names.size()];
    int total = 0;

    while(true){
        int health =  1 + rand() % 10;      // 50-100
        int strength = 1 + rand() % 10;     // 1-10
        int durability = 1 + rand() % 10;   // 1-10
        total = health + strength + durability;
        if(total > maxvalue){
            continue;
        }
        return Fighter(name, health, strength, durability);
    }
}

}

void Save(Fighter_API::Fighter &f){
    string filename = "save/save.txt";
    EnsureSaveDir();
    ifstream check(filename);
    bool exists = (bool)check;
    check.close();
    if (!exists){
        ofstream outfile(filename);
        outfile << "New game saved\n";
        outfile.close();
    }
    ofstream out(filename);
    out << f.FighterName << " " << f.Health << " " << f.Strength << " " << f.Durability << endl;
}

Fighter_API::Fighter Load(){
    ifstream in("save/save.txt");
    string name;
    int health = 0, strength = 0, durability = 0;
    in >> name >> health >> strength >> durability;
    in.close();
    if (name.empty() || health <= 0 || strength <= 0 || durability <= 0){
        // Save is corrupt — fall back to a fresh character
        Fighter_API::Fighter i = Fighter_API::Character_creation();
        Save(i);
        return i;
    }
    return Fighter_API::Fighter(name, health, strength, durability);
}
 
int main()
{
    //1 = game over, 0 = continue
    int gameover = 0;
    // NPC fighter (changes every game)
    Fighter_API::Fighter f1 = Fighter_API::Generate_Fighter();
    // Player fighter (load progress, or create + save if no save exists)
    Fighter_API::Fighter f2 = Load();

    //gameplay entrance

    while(gameover == 0){
        Dialog("FIGHTER 1: " + f2.FighterName + ": " + to_string(f2.Health) + "/" + to_string(f2.Strength) + "/" + to_string(f2.Durability), 40, false, true);
        Dialog("VS", 40, false, true);
        Dialog("FIGHTER 2: " + f1.FighterName + ": " + to_string(f1.Health) + "/" + to_string(f1.Strength) + "/" + to_string(f1.Durability), 40, false, true);
        vector<Fighter_API::Fighter> battle = { f2, f1 };
        int RPS = 3;
        RockPaperScissors(RPS);

        // Whoever won RPS goes first: player = battle[0], NPC = battle[1]
        int turn = (RPS == 1) ? 0 : 1;
        Fight(battle, turn);

        // Battle is over
        if (battle[0].Health <= 0)
            Dialog(battle[1].FighterName + " wins!", 40, false, true);
        else
            Dialog(battle[0].FighterName + " wins!", 40, false, true);
        gameover = 1;

    }

    return 0;
}