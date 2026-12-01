#include "headers/game.hpp"

// Decides who goes first: player = battle[0], NPC = battle[1].
// RPS = 1 player won, 2 player lost, 3 = None.
void RockPaperScissors(int &RPS){
    string minigame_1 = "";
    string AI_minigame_1 = "";
    while(RPS == 3){
        // if RPS is 1 = won, else if 2 = lost, set to 3 indicating no decision//

        //AI turn
        int random_minigame_1 = rand() % 3;
        switch(random_minigame_1){
            case 0:
                Dialog("NPC: Rock", 40, false, false);
                AI_minigame_1 = "rock";
                break;
            case 1:
                Dialog("NPC: Paper", 40, false, false);
                AI_minigame_1 = "paper";
                break;
            case 2:
                Dialog("NPC: scissors", 40, false, false);
                AI_minigame_1 = "scissors";
                break;
            default:
                Dialog("NPC: None", 40, false, false);
        }

        //Player turn
        Dialog("\nWho goes first? rock, paper, or scissors?: ", 40, false, false);
        cin >> minigame_1;

        minigame_1 = ToLowercase(minigame_1);

        if (minigame_1 != "rock" && minigame_1 != "paper" && minigame_1 != "scissors"){
            Dialog("Invalid choice. Try again.", 40, false, true);
            continue;
        }

        if (AI_minigame_1 == minigame_1){
            Dialog("Tie, Try again.", 40, false, true);
            continue;
        }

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
}


void Playout(vector<Fighter_API::Fighter> &battle){
    for(int i = 0; i < battle.size(); ++i){
        // The opponent of battle[i] is battle[1 - i]
        switch(battle[i].stored_action){
            case Action::attack:
                battle[i].Attack(battle[1 - i], battle[i].Strength);
                break;
            case Action::defend:
                battle[i].Defend(battle[1 - i]);
                break;
            case Action::heal:
                battle[i].Heal(battle[1 - i]);
                break;
        }
        battle[i].resetactions();
    }
    Dialog("...", 950, true);
    ClearScreen();
}

// the function is in placeholder.
Action AI_select(Fighter_API::Fighter &current){
    Action action;
    switch (rand() % 3){
        case 0:
            action = Action::attack;
            break;
        case 1:
            action = Action::defend;
            break;
        default:
            action = Action::heal;
            break;
    }

    current.stored_action = action;
    current.done_action = true;
    return current.stored_action;
}

Action Fight_select(Fighter_API::Fighter &current){
    while (true){
        Dialog(current.FighterName + " -> Attack / Defend / Heal? ", 25, false, false);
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
            Dialog("Invalid choice. Try again.", 10, false, true);
            continue;
        }

        current.stored_action = action;
        break;
    }
    current.done_action = true;
    return current.stored_action;
}

// Runs the fight until one fighter is down.
// battle[0] = player, battle[1] = NPC. turn = who moves first.
void Fight(vector<Fighter_API::Fighter> &battle, int turn){
    while (battle[0].Health > 0 && battle[1].Health > 0){

        // Both fighters pick an action, starting with whoever goes first.
        for (int i = turn; i < turn + 2; ++i){
            if (i % 2 == 0)
                Fight_select(battle[i % 2]);
            else
                AI_select(battle[i % 2]);
        }

        // Resolve each fighter's stored action this round.
        Playout(battle);

        for (int i = 0; i < 2; ++i){
            battle[i].status(battle[i]);
        }
        // Keep the turn order fixed: whoever won RPS always goes first.
        Dialog("\nEnd turn", 40, false, true);
    }
}
