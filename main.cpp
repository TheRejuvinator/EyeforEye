#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>   // rand(), srand()
#include <vector>    // list of names
#include <ctime>     // time() for seeding rand
#include "headers/helpers.hpp"  // ReadInt() and other shared helpers
using namespace std;

enum Action { attack, defend, parry, heal };
namespace Fighter_API {
class Fighter{
public:
    string FighterName;
    int Health;
    int Strength;
    int Durability;
    Action stored_action;

    Fighter(string fightername_, int health_, int strength_, int durability_){
        FighterName = fightername_;
        Health = health_;
        Strength = strength_;
        Durability = durability_;
    }

    // Turn actions (stubs to implement) - made explicit inline functions
    void Attack(Fighter &target, int damage) {
        std::cout << "Fighter (" << FighterName << ") threw a punch!" << std::endl;
        target.Health -= damage;
    }
    
    void Defend(Fighter &target) {
        std::cout << "Fighter (" << FighterName << ") guarded up!" << std::endl;
    }
    
    void Parry(Fighter &target) {
        std::cout << "Fighter (" << FighterName << ") blocked the attack!" << std::endl;
    }
    
    void Heal(Fighter &target) {
        std::cout << "Fighter (" << FighterName << ") recovered health!" << std::endl;
    }
    
};

Fighter Character_creation(){
    // No save file: custom character creation, then save it
    string name;
    int health, strength, durability;
    cout << "No save file found. Create a new character:\n";
    cout << "Name: ";
    cin >> name;
    if (name.size() > 32){
        cout << "Name too long (max 32 characters). Using default.\n";
        name = "Fighter";
    }
    // Optionally reject non-alphanumeric characters
    for (char &c : name){
        if (!isalnum(static_cast<unsigned char>(c))) c = '_';
    }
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
                // Keep asking until the player commits to a valid action,
                while (true){
                    cout << current.FighterName << " -> Attack / Defend / Parry / Heal? ";
                    string choice;
                    cin >> choice;
                    choice = ToLowercase(choice);

                    Action action;
                    if (choice == "attack")
                        action = Action::attack;
                    else if (choice == "defend")
                        action = Action::defend;
                    else if (choice == "parry")
                        action = Action::parry;
                    else if (choice == "heal")
                        action = Action::heal;
                    else{
                        cout << "Invalid choice. Try again.\n";
                        continue;
                    }
                    
                    current.stored_action = action;
                    break;
                }
            }
            else{
                int random_action = rand() % 4;
                Action action;
                switch (random_action){
                    case 0: 
                    action = Action::attack;
                    break;
                    case 1: 
                    action = Action::defend; 
                    break;
                    case 2: 
                    action = Action::parry; 
                    break;
                    case 3: 
                    action = Action::heal;  
                    break;
                }
                opponent.stored_action = action;
            }

            //Battle results play out here from choices.
            for(int i = 0; i < battle.size(); ++i){
                // The opponent of battle[i] is battle[1 - i]
                switch(battle[i].stored_action){
                    case Action::attack:
                        battle[i].Attack(battle[1 - i], battle[i].Strength);
                        break;
                    case Action::defend:
                        battle[i].Defend(battle[1 - i]);
                        break;
                    case Action::parry:
                        battle[i].Parry(battle[1 - i]);
                        break;
                    case Action::heal:
                        battle[i].Heal(battle[1 - i]);
                        break;
                }
            }

            // Both sides have now had their action, so the round plays out.
            turn = 1 - turn;   // hand the turn over
            cout << endl << "TURN: " << turn << endl;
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