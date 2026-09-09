#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

// ACTION and GOTO tables
map<pair<int, char>, string> action;
map<pair<int, char>, int> go_to;

// Production rules
// Rule 1: S -> C C
// Rule 2: C -> c C
// Rule 3: C -> d

char lhs[] = {' ', 'S', 'C', 'C'};

// Length of RHS of each production
int rlen[] = {0, 2, 2, 1};

void initTable() {

    // ---------------- ACTION TABLE ----------------

    action[{0, 'c'}] = "s3";
    action[{0, 'd'}] = "s4";

    action[{1, '$'}] = "acc";

    action[{2, 'c'}] = "s6";
    action[{2, 'd'}] = "s7";

    action[{3, 'c'}] = "s3";
    action[{3, 'd'}] = "s4";

    action[{4, 'c'}] = "r3";
    action[{4, 'd'}] = "r3";

    action[{5, '$'}] = "r1";

    action[{6, 'c'}] = "s6";
    action[{6, 'd'}] = "s7";

    action[{7, '$'}] = "r3";

    action[{8, 'c'}] = "r2";
    action[{8, 'd'}] = "r2";

    action[{9, '$'}] = "r2";


    // ---------------- GOTO TABLE ----------------

    go_to[{0, 'S'}] = 1;
    go_to[{0, 'C'}] = 2;

    go_to[{2, 'C'}] = 5;

    go_to[{3, 'C'}] = 8;

    go_to[{6, 'C'}] = 9;
}

int main() {

    initTable();

    string input;

    cout << "Enter input string (use c and d, end with $):" << endl;
    cin >> input;

    // Check input
    if (input.empty() || input.back() != '$') {
        cout << "Error: Input must end with $." << endl;
        return 0;
    }

    vector<int> stateStack;
    vector<char> symStack;

    // Initial state
    stateStack.push_back(0);

    int i = 0;

    cout << "\nStack\t\tInput\t\tAction" << endl;
    cout << "----------------------------------------" << endl;

    while (true) {

        int s = stateStack.back();

        // Prevent accessing outside input
        if (i >= (int)input.size()) {
            cout << "Error: Unexpected end of input." << endl;
            break;
        }

        char a = input[i];

        // Display symbol stack
        for (char c : symStack) {
            cout << c;
        }

        cout << "\t\t" << input.substr(i) << "\t\t";

        // Check ACTION table
        if (!action.count({s, a})) {
            cout << "Reject" << endl;
            break;
        }

        string act = action[{s, a}];

        // ---------------- ACCEPT ----------------

        if (act == "acc") {

            cout << "Accept" << endl;
            break;
        }

        // ---------------- SHIFT ----------------

        else if (act[0] == 's') {

            int ns = stoi(act.substr(1));

            symStack.push_back(a);
            stateStack.push_back(ns);

            i++;

            cout << "Shift " << ns << endl;
        }

        // ---------------- REDUCE ----------------

        else if (act[0] == 'r') {

            int p = stoi(act.substr(1));

            // Check stack size
            if (rlen[p] > (int)symStack.size()) {
                cout << "Error: Invalid reduction." << endl;
                break;
            }

            // Pop RHS symbols and states
            for (int k = 0; k < rlen[p]; k++) {
                stateStack.pop_back();
                symStack.pop_back();
            }

            // Get LHS
            char A = lhs[p];

            // Check GOTO table
            if (!go_to.count({stateStack.back(), A})) {
                cout << "Error: Invalid GOTO entry." << endl;
                break;
            }

            int ns = go_to[{stateStack.back(), A}];

            // Push LHS and new state
            symStack.push_back(A);
            stateStack.push_back(ns);

            // Display production
            cout << "Reduce by ";

            if (p == 1)
                cout << "S -> C C";
            else if (p == 2)
                cout << "C -> c C";
            else if (p == 3)
                cout << "C -> d";

            cout << endl;
        }

        else {
            cout << "Reject" << endl;
            break;
        }
    }

    return 0;
}