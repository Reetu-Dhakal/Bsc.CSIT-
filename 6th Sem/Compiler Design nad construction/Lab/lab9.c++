#include <iostream>
#include <string>
using namespace std;

// Productions used for reduction
string prod[] = {
    "E+E",
    "E*E",
    "(E)",
    "i"
};

int n = 4;

// Function to reduce the stack
bool tryReduce(string &s)
{
    for (int i = 0; i < n; i++)
    {
        int len = prod[i].length();

        // Check whether the stack ends with a production
        if (s.length() >= len &&
            s.substr(s.length() - len) == prod[i])
        {
            // Replace the production with E
            s = s.substr(0, s.length() - len) + "E";

            cout << "Reduce by " << prod[i] << " -> E" << endl;
            return true;
        }
    }

    return false;
}

int main()
{
    string input;

    cout << "Enter input string (use i for id and end with $): ";
    cin >> input;

    // Check whether input ends with $
    if (input.empty() || input.back() != '$')
    {
        cout << "Error: Input must end with $" << endl;
        return 0;
    }

    string stack = "";
    int i = 0;

    cout << "\nStack\t\tInput\t\tAction" << endl;
    cout << "---------------------------------------------" << endl;

    while (true)
    {
        cout << stack << "\t\t"
             << input.substr(i) << "\t\t";

        // Try reduction first
        if (tryReduce(stack))
        {
            continue;
        }

        // Shift operation
        if (i < input.length() && input[i] != '$')
        {
            stack += input[i];
            i++;

            cout << "Shift" << endl;
        }
        else
        {
            // Accept or reject
            if (stack == "E" && input[i] == '$')
            {
                cout << "Accept" << endl;
            }
            else
            {
                cout << "Reject" << endl;
            }

            break;
        }
    }

    return 0;
}