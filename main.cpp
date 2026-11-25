#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>   // rand(), srand()
#include <limits>    // numeric_limits
#include <vector>    // list of names
#include <ctime>     // time() for seeding rand
using namespace std;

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
    private:
    int six_dice;   // up to 6 dice, 2 values each
};

// Reads a valid integer from cin, re-asking until the input is a whole number.
// Reads the input as text and checks that it is all digits,
// so input like "amy" or "1.52" is rejected and you are told to try again.
int ReadInt(const string &prompt){
    string input;
    while (true){
        cout << prompt;
        if (!(cin >> input)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "That is not a valid whole number. Try again.\n";
            continue;
        }
        // Every character must be a digit (an optional leading minus is allowed)
        bool valid = !input.empty();
        size_t start = 0;
        if (input[0] == '-'){
            start = 1;
        }
        for (size_t i = start; i < input.size(); i++){
            if (input[i] < '0' || input[i] > '9'){
                valid = false;
                break;
            }
        }
        // 9 digits after the sign always fits in an int
        if (valid && input.size() - start <= 9){
            return stoi(input);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "That is not a valid whole number. Try again.\n";
    }
}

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

// Picks a random fighter: name from Json/Names.json, random stats.
Fighter Generate_Fighter(){
    // Seed the random number generator once
    static bool seeded = false;
    if (!seeded){
        srand(time(nullptr));
        seeded = true;
    }

    // Read the names out of Json/Names.json.
    // The file is just a JSON array of strings, e.g.:
    //   ["James Anderson", "Maria Thompson", ...]
    // So each name sits between a pair of quotes on its own line.
    string filename = "Json/Names.json";
    ifstream in(filename);
    vector<string> names;
    if (in){
        string line, name;
        while (getline(in, line)){
            size_t open = line.find('"');
            if (open == string::npos) continue;
            size_t close = line.find('"', open + 1);
            if (close == string::npos) continue;
            name = line.substr(open + 1, close - open - 1);
            if (!name.empty())
                names.push_back(name);
        }
        in.close();
    }

    // If the file was missing or empty, fall back to a default name
    if (names.empty()){
        names.push_back("Mysterious Stranger");
    }

    string name = names[rand() % names.size()];
    int health = 50 + rand() % 51;      // 50-100
    int strength = 1 + rand() % 10;     // 1-10
    int durability = 1 + rand() % 10;   // 1-10

    return Fighter(name, health, strength, durability);
}

void Save(Fighter &f){
    string filename = "save.txt";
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

Fighter Load(){
    string filename = "save.txt";
    ifstream check(filename);
    bool exists = (bool)check;
    check.close();
    if (!exists){
        Fighter i = Character_creation();
        Save(i);
        return i;
    }
    // Load existing save
    ifstream in(filename);
    string name;
    int health, strength, durability;
    in >> name >> health >> strength >> durability;
    in.close();
    return Fighter(name, health, strength, durability);
}



int main()
{
    //1 = game over, 0 = continue
    int gameover = 0;
    string minigame_1 = "";
    // NPC fighter (changes every game)
    Fighter f1 = Generate_Fighter();
    // Player fighter (load progress, or create + save if no save exists)
    Fighter f2 = Load();

    //gameplay entrance

    while(gameover == 0){
        cout << endl << "FIGHTER 1: " << f2.FighterName << ": " << f2.Health << "/" << f2.Strength << "/" + f2.Durability << endl;
        cout << endl << "VS" << endl;
        cout << endl << "FIGHTER 1: " << f2.FighterName << ": " << f2.Health << "/" << f2.Strength << "/" + f2.Durability << endl;

        // rock paper scissors.

        cout << "Who goes first? rock, paper, or scissors?: ";
        cin >> minigame_1;

        gameover = 1;

    }

    return 0;
}
