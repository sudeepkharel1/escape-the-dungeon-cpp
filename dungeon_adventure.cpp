#include <iostream>
#include <limits>
using namespace std;

int getChoice(int minV, int maxV) {
    int x;
    while (true) {
        if (cin >> x && x >= minV && x <= maxV) {
            // clear leftover characters
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Please enter a number between " << minV << " and " << maxV << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

char getYesNo() {
    char c;
    while (true) {
        if (cin >> c) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (c == 'y' || c == 'Y') return 'y';
            if (c == 'n' || c == 'N') return 'n';
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Please enter y or n: ";
    }
}

int main() {
    // Simple game state
    int health = 100;
    bool hasTorch = false;
    bool hasKey = false;
    bool leverPulled = false;     // from a challenge
    bool foundShortcut = false;   // alternate win route

    // Introduction
    cout << "Welcome to \"Escape the Dungeon\"!\n";
    cout << "You wake in a dark cell. Your mission: find a way out.\n\n";

    // --- First room (nested if-else example) ---
    cout << "You can check:\n";
    cout << " 1) Loose brick\n";
    cout << " 2) Straw bed\n";
    cout << " 3) Iron door\n";
    cout << "Choose [1-3]: ";
    int firstChoice = getChoice(1, 3);

    if (firstChoice == 1) {
        cout << "You find a small TORCH behind the brick.\n";
        hasTorch = true;
    } else if (firstChoice == 2) {
        cout << "A rusty nail pokes you (-5 HP), but you find a small KEY.\n";
        health -= 5;
        hasKey = true;
    } else { // 3
        cout << "You see three loose stones. Try a sequence now? (y/n): ";
        if (getYesNo() == 'y') {
            cout << "Enter three choices (1-3). First: ";
            int a = getChoice(1, 3);
            cout << "Second: ";
            int b = getChoice(1, 3);
            cout << "Third: ";
            int c = getChoice(1, 3);

            if (a == 2 && b == 3 && c == 1) {
                cout << "A hidden panel opens. You find a healing potion (+10 HP).\n";
                health += 10;
                if (health > 100) health = 100;
            } else {
                cout << "Nothing happens. Your fingers hurt (-3 HP).\n";
                health -= 3;
            }
        } else {
            cout << "You step back from the door.\n";
        }
    }

    if (health <= 0) {
        cout << "\nYou collapse from your injuries.\nGAME OVER\n";
        return 0;
    }

    // --- Corridor (simple branch + small penalty without torch) ---
    cout << "\nYou leave the cell and reach a corridor:\n";
    cout << " 1) Left passage (cool breeze)\n";
    cout << " 2) Right passage (warm air, low growl)\n";
    cout << "Choose [1-2]: ";
    int hall = getChoice(1, 2);

    if (!hasTorch) {
        cout << "It is very dark. You stumble (-5 HP).\n";
        health -= 5;
        if (health <= 0) {
            cout << "\nYou collapse in the corridor.\nGAME OVER\n";
            return 0;
        }
    }

    if (hall == 1) {
        // --- Major decision handled by a switch ---
        cout << "\nYou find a small shrine with three options:\n";
        cout << " 1) Courage (fight)\n";
        cout << " 2) Wisdom  (riddle)\n";
        cout << " 3) Patience (wait)\n";
        cout << "Choose [1-3]: ";
        int shrine = getChoice(1, 3);

        switch (shrine) {
            case 1: { // fight
                cout << "A stone guardian attacks!\n";
                cout << "Block direction:\n 1) Left  2) Right\nChoose [1-2]: ";
                int block = getChoice(1, 2);
                if ((block == 1 && hasTorch) || (block == 2 && hasKey)) {
                    cout << "You block and smash a LEVER. Mechanisms rumble.\n";
                    leverPulled = true;
                } else {
                    cout << "You are hit (-20 HP) but you still reach the lever.\n";
                    health -= 20;
                    leverPulled = true;
                }
                break;
            }
            case 2: { // riddle
                cout << "Riddle: \"I speak without a mouth and hear without ears. What am I?\"\n";
                cout << " 1) Echo  2) Fire  3) Shadow\nChoose [1-3]: ";
                int ans = getChoice(1, 3);
                if (ans == 1) {
                    cout << "Correct! You receive an extra KEY.\n";
                    hasKey = true;
                } else {
                    cout << "Wrong! A gust knocks you down (-10 HP).\n";
                    health -= 10;
                }
                break;
            }
            case 3: { // wait
                cout << "You wait quietly. A small hidden door slides open.\n";
                foundShortcut = true;
                break;
            }
        }
    } else {
        // simple right-path consequence
        cout << "\nA sleepy beast lies beyond a rusty gate. Try to sneak? (y/n): ";
        if (getYesNo() == 'y') {
            if (hasTorch) {
                cout << "The torch crackles but you freeze. The beast settles. You pass.\n";
            } else {
                cout << "You trip in the dark. The beast swipes (-15 HP).\n";
                health -= 15;
            }
        } else {
            cout << "You rush the gate. The beast charges (-25 HP).\n";
            health -= 25;
        }
    }

    if (health <= 0) {
        cout << "\nYou are too hurt to continue.\nGAME OVER\n";
        return 0;
    }

    // --- Final door (simple logic with && and ||) ---
    cout << "\nYou reach a massive door with two keyholes.\n";
    bool canOpen = (hasKey && leverPulled) || (hasKey && foundShortcut);

    if (!canOpen) {
        cout << "The door will not open. You needed a key plus help (lever or shortcut).\n";
        cout << "GAME OVER\n";
        return 0;
    }

    cout << "Your key works with the door’s mechanism. It opens!\n";
    if (health >= 50) cout << "You step into the night, strong and free. YOU WIN!\n";
    else              cout << "You escape—hurt, but alive. YOU WIN!\n";

    cout << "Thanks for playing!\n";
    return 0;
}