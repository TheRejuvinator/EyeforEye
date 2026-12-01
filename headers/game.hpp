#include <iostream>
#include <string>
#include <vector>
#include "helpers.hpp"   // Dialog() and other shared helpers
using namespace std;

// The action a fighter can take on their turn.
enum Action { attack, defend, parry, heal, None };

// The states the game can be in.
enum gamestate { prologue, RPS, fight_decision, fight_playout };

namespace Fighter_API {

class Fighter{
public:
    string FighterName;
    int Health;
    int Strength;
    int Durability;
    Action stored_action;
    bool done_action;

    Fighter(string fightername_, int health_, int strength_, int durability_){
        FighterName = fightername_;
        Health = health_;
        Strength = strength_;
        Durability = durability_;
        resetactions();
    }

    void status(Fighter &target){
        string level, color;
        if (target.Health <= 30){ level = "low"; color = "\033[31m"; }
        else if (target.Health <= 60){ level = "medium"; color = "\033[33m"; }
        else{ level = "full"; color = "\033[32m"; }
        Dialog("\n" + target.FighterName + ": " + color + level + "\033[0m", 5, false, true);
    }

    void resetactions(){
        done_action = false;
        stored_action = None;
    }

    void Attack(Fighter &target, int damage) {
        string line = "Fighter (" + FighterName + ") threw a punch!";
        Dialog(line, 40, false, true);
        target.Health -= damage;
    }

    bool Defend(Fighter &target) {
        Dialog("Fighter (" + FighterName + ") guarded up!", 40, false, true);
        return true;
    }

    void Parry(Fighter &target) {
        Dialog("Fighter (" + FighterName + ") blocked the attack!", 40, false, true);
    }

    void Heal(Fighter &target) {
        Dialog("Fighter (" + FighterName + ") recovered health!", 40, false, true);
    }
};

}

// ---- Function declarations (defined in game.cpp) ------------

// Decides who goes first: player = battle[0], NPC = battle[1].
// RPS = 1 player won, 2 player lost, 3 no decision yet.
void RockPaperScissors(int &RPS);

// Resolves each fighter's stored action this round.
void Playout(vector<Fighter_API::Fighter> &battle);

// Asks the player to pick an action for the fighter.
Action Fight_select(Fighter_API::Fighter &current);

// Primitive AI: picks a random action (attack, defend, or heal) for the fighter.
Action AI_select(Fighter_API::Fighter &current);

// Runs the fight until one fighter is down.
// battle[0] = player, battle[1] = NPC. turn = who moves first.
void Fight(vector<Fighter_API::Fighter> &battle, int turn);