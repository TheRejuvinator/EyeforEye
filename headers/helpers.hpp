#include <iostream>
#include <fstream>   // ifstream
#include <string>
#include <limits>    // numeric_limits
#include <cctype>    // std::tolower
#include <cstdlib>   // system
#include <filesystem>
#include <thread>    // this_thread::sleep_for
#include <chrono>    // milliseconds
using namespace std;

// Forward declaration so the helpers above can call Dialog.
inline void Dialog(const string &text, int ms_per_char, bool wait_input, bool newline);

// Reads a valid integer from cin, re-asking until the input is a whole number.
// Reads the input as text and checks that it is all digits
inline int ReadInt(const string &prompt){
    string input;
    while (true){
        cout << prompt;
        if (!(cin >> input)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            Dialog("That is not a valid whole number. Try again.", 10, false, true);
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
        Dialog("That is not a valid whole number. Try again.", 10, false, true);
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

//   ms_per_char  — pause between characters (default 40 ms).
//   wait_input  — if true, pause at the end until the user presses
//                 Enter (like the "press to continue" prompt).
//   newline     — if true, print a newline after the text.
inline void Dialog(const string &text, int ms_per_char = 40, bool wait_input = false, bool newline = false){
    for (char c : text){
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(ms_per_char));
    }
    if (newline)
        cout << endl;
    if (wait_input){
        cout << endl << "Press Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }
}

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

inline void ClearScreen(){
#if defined(_WIN32)
    system("cls");
#else
    system("clear");
#endif
}


