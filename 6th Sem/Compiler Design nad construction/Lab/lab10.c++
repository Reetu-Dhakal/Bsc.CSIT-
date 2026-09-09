#include <iostream>
#include <string>
using namespace std;

// Production rules
string prod[] = {"E+E", "E*E", "(E)", "i"};

int n = 4;

// Function to reduce the stack
bool tryReduce(string &s) {

    for (int i = 0; i < n; i++) {

        int len = prod[i].size();

        // Check whether the stack ends with a production
        if ((int)s.size() >= len &&
            s.substr(s.size() - len) == prod[i]) {

            // Replace the production with E
            s = s.substr(0, s.size() - len) + "E";

            return true;
        }
    }

    return false;
}

int main() {

    string input;

    cout << "Enter input string (use i for id, end with $):" << endl;
    cin >> input;

    // Check input format
    if (input.empty() || input.back() != '$') {
        cout << "Error: Input must end with $." << endl;
        return 0;
    }

    string stack = "";
    int i = 0;

    cout << "\nStack\t\tInput\t\tAction" << endl;
    cout << "----------------------------------------" << endl;

    while (true) {

        // Display stack and remaining input
        cout << stack << "\t\t" << input.substr(i) << "\t\t";

        // Try reduction first
        if (tryReduce(stack)) {

            cout << "Reduce" << endl;
            continue;
        }

        // Shift if input is not $
        if (i < (int)input.size() && input[i] != '$') {

            stack += input[i];
            i++;

            cout << "Shift" << endl;
            continue;
        }

        // Accept or reject
        if (stack == "E")
            cout << "Accept" << endl;
        else
            cout << "Reject" << endl;

        break;
    }

    return 0;
}