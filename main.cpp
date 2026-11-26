#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>   // rand(), srand()
#include <vector>    // list of names
#include <ctime>     // time() for seeding rand
#include "headers/helpers.hpp"  // ReadInt() and other shared helpers
using namespace std;

namespace Fighter_API {
class Fighter{
    public:
    string FighterName;
    int Health;
    int Strength;
    int Durability;
    Fighter(string fightername_, int health_, int strength_, int durability_){
        FighterName = fightername_;
        Health = health_;
        Strength = strength_;
        Durability = durability_;
    }
    // Rolls `setdice_` dice (1-6) and returns the total
    // (2 values are stored in six_dice, then summed)
    int rolldice(int setdice_){
        int total = 0;
        for (int i = 0; i < setdice_; i++){
            six_dice = rand() % 6 + 1;   // random value 1-6
            total += six_dice;
        }
        return total;
    }

    // Turn actions (stubs to implement)
    void Attack(){
    }
    void Defend(){
    }
    void Parry(){
    }
    void Heal(){
    }

    private:
    int six_dice;   // up to 6 dice, 2 values each
};

Fighter Character_creation(){
    // No save file: custom character creation, then save it
    string name;
    int health, strength, durability;
    cout << "No save file found. Create a new character:\n";
    cout << "Name: ";
    cin >> name;
    health = ReadInt("Health: ");
    strength = ReadInt("Strength: ");
    durability = ReadInt("Durability: ");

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
    int health = 50 + rand() % 51;      // 50-100
    int strength = 1 + rand() % 10;     // 1-10
    int durability = 1 + rand() % 10;   // 1-10

    return Fighter(name, health, strength, durability);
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
    string filename = "save/save.txt";
    EnsureSaveDir();
    ifstream check(filename);
    bool exists = (bool)check;
    check.close();
    if (!exists){
        Fighter_API::Fighter i = Fighter_API::Character_creation();
        Save(i);
        return i;
    }
    // Load existing save
    ifstream in(filename);
    string name;
    int health, strength, durability;
    in >> name >> health >> strength >> durability;
    in.close();
    return Fighter_API::Fighter(name, health, strength, durability);
}
 
int main()
{
    //1 = game over, 0 = continue
    int gameover = 0;
    string minigame_1 = "";
    string AI_minigame_1 = "";
    // NPC fighter (changes every game)
    Fighter_API::Fighter f1 = Fighter_API::Generate_Fighter();
    // Player fighter (load progress, or create + save if no save exists)
    Fighter_API::Fighter f2 = Load();

    //gameplay entrance

    while(gameover == 0){
        cout << endl << "FIGHTER 1: " << f2.FighterName << ": " << f2.Health << "/" << f2.Strength << "/" << f2.Durability << endl;
        cout << endl << "VS" << endl;
        cout << endl << "FIGHTER 2: " << f1.FighterName << ": " << f1.Health << "/" << f1.Strength << "/" << f1.Durability << endl;
        vector<Fighter_API::Fighter> battle = { f2, f1 };
        int RPS = 3;
        while(RPS != 3){
            // rock paper scissors.
            // if RPS is 1 = won, else if 2 = lost, set to 3 indicating no decision//

            //AI turn
            int random_minigame_1 = rand() % 3;
            switch(random_minigame_1){
                case 0:
                cout << "NPC: Rock";
                AI_minigame_1 = "rock";
                break;
                case 1:
                cout << "NPC: Paper";
                AI_minigame_1 = "paper";
                break;
                case 2:
                cout << "NPC: scissors";
                AI_minigame_1 = "scissors";
                break;
                default:
                cout << "NPC: None";
            }

            //Player turn
            cout << endl << "Who goes first? rock, paper, or scissors?: ";
            cin >> minigame_1;

            minigame_1 = ToLowercase(minigame_1);

            if (minigame_1 != "rock" && minigame_1 != "paper" && minigame_1 != "scissors"){
                cout << "Invalid choice. Try again.\n";
                continue;
            }

            // Tie: no decision, play again
            if (AI_minigame_1 == minigame_1){
                cout << "Tie, Try again.\n";
                continue;
            }
            // rock beats scissors, scissors beats paper, paper beats rock
            else if ((AI_minigame_1 == "rock" && minigame_1 == "paper") ||
                     (AI_minigame_1 == "paper" && minigame_1 == "scissors") ||
                     (AI_minigame_1 == "scissors" && minigame_1 == "rock")){
                RPS = 1;   // player won
                break;
            }
            else{
                RPS = 2;   // player lost
                break;
            }
        }

        // Whoever won RPS goes first: player = battle[0], NPC = battle[1]
        int turn = (RPS == 1) ? 0 : 1;

        while (battle[0].Health > 0 && battle[1].Health > 0){
            Fighter_API::Fighter &current  = battle[turn];
            Fighter_API::Fighter &opponent = battle[1 - turn];

            if (turn == 0){
                cout << current.FighterName << " -> Attack / Defend / Parry / Heal? ";
                string choice;
                cin >> choice;
                choice = ToLowercase(choice);
                if (choice == "attack")
                    current.Attack();
                else if (choice == "defend")
                    current.Defend();
                else if (choice == "parry")
                    current.Parry();
                else if (choice == "heal")
                    current.Heal();
                else
                    cout << "Invalid choice.\n";
            }
            else{

                current.Attack();
            }

            turn = 1 - turn;   // hand the turn over
        }

        // Battle is over
        if (battle[0].Health <= 0)
            cout << battle[1].FighterName << " wins!\n";
        else
            cout << battle[0].FighterName << " wins!\n";
        gameover = 1;

    }

    return 0;
}
