#pragma once
// ============================================================
//  helpers.hpp — shared helper functions
// ============================================================

#include <iostream>
#include <string>
#include <limits>    // numeric_limits
#include <cctype>    // std::tolower
#include <filesystem>
using namespace std;

// Reads a valid integer from cin, re-asking until the input is a whole number.
// Reads the input as text and checks that it is all digits,
// so input like "amy" or "1.52" is rejected and you are told to try again.
inline int ReadInt(const string &prompt){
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
        // 9 digits after the sign always fits in an int.
        // start < input.size() guarantees at least one digit after an optional minus
        if (valid && start < input.size() && input.size() - start <= 9){
            return stoi(input);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "That is not a valid whole number. Try again.\n";
    }
}

// Reads one names file (a JSON object with first_names and last_names
// arrays) and appends its names to the given vectors.
// Both Json/Names.json and Json/Names_Modded.json share this format:
//   { "first_names": ["James", "Maria", ...],
//     "last_names":  ["Anderson", "Thompson", ...] }
// Each name sits between a pair of quotes on its own line,
// and the section header tells us which list to add it to.
inline void ReadNames(const string &filename, vector<string> &first_names, vector<string> &last_names){
    ifstream in(filename);
    int section = 0;   // 0 = none, 1 = first_names, 2 = last_names
    if (in){
        string line, name;
        while (getline(in, line)){
            if (line.find("\"first_names\"") != string::npos){
                section = 1;
                continue;
            }
            if (line.find("\"last_names\"") != string::npos){
                section = 2;
                continue;
            }
            if (line.find(']') != string::npos){
                section = 0;
                continue;
            }
            size_t open = line.find('"');
            if (open == string::npos) continue;
            size_t close = line.find('"', open + 1);
            if (close == string::npos) continue;
            name = line.substr(open + 1, close - open - 1);
            if (name.empty())
                continue;
            if (section == 1)
                first_names.push_back(name);
            else if (section == 2)
                last_names.push_back(name);
        }
        in.close();
    };
}

// Converts a string to lowercase and returns it.
// Works on any string, e.g. ToLowercase("Rock") -> "rock".
inline string ToLowercase(const string &s){
    string result = s;
    for (char &c : result){
        c = std::tolower(c);static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return result;
}


// Makes sure the save/ folder exists before we try to read or write
// save/save.txt. create_directories does nothing if it already exists.
inline void EnsureSaveDir(){
    namespace fs = std::filesystem;
    fs::create_directories("save");
}
