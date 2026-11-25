#pragma once
// ============================================================
//  helpers.h — shared helper functions
// ============================================================

#include <iostream>
#include <string>
#include <limits>    // numeric_limits
#include <cctype>    // std::tolower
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

// Converts a string to lowercase and returns it.
// Works on any string, e.g. ToLowercase("Rock") -> "rock".
inline string ToLowercase(const string &s){
    string result = s;
    for (char &c : result){
        c = std::tolower(c);
    }
    return result;
}
