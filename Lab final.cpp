#include <iostream>
#include <string>
using namespace std;
// DFA checking function
bool checkDFA(string input)
{
    // Initial state
    char state = 'A';
    // Final states
    string finalStates = "DFHJLNOPQSTUVWY";
    // Process each input character
    for (char ch : input)
    {
        switch (state)
        {
            case 'A':
                if (ch == 'a') state = 'Z';
                else if (ch == 'b') state = 'B';
                else return false;
                break;
            case 'B':
                if (ch == 'a') state = 'C';
                else if (ch == 'b') state = 'Z';
                else return false;
                break;
            case 'C':
                if (ch == 'a') state = 'D';
                else if (ch == 'b') state = 'E';
                else return false;
                break;
            case 'D':
                if (ch == 'a') state = 'F';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'E':
                if (ch == 'a') state = 'H';
                else if (ch == 'b') state = 'I';
                else return false;
                break;
            case 'F':
                if (ch == 'a') state = 'F';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'G':
                if (ch == 'a') state = 'J';
                else if (ch == 'b') state = 'K';
                else return false;
                break;
            case 'H':
                if (ch == 'a') state = 'L';
                else if (ch == 'b') state = 'M';
                else return false;
                break;
            case 'I':
                if (ch == 'a') state = 'D';
                else if (ch == 'b') state = 'I';
                else return false;
                break;
            case 'J':
                if (ch == 'a') state = 'N';
                else if (ch == 'b') state = 'O';
                else return false;
                break;
            case 'K':
                if (ch == 'a') state = 'P';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'L':
                if (ch == 'a') state = 'F';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'M':
                if (ch == 'a') state = 'Q';
                else if (ch == 'b') state = 'R';
                else return false;
                break;
            case 'N':
                if (ch == 'a') state = 'N';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'O':
                if (ch == 'a') state = 'S';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'P':
                if (ch == 'a') state = 'L';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'Q':
                if (ch == 'a') state = 'T';
                else if (ch == 'b') state = 'U';
                else return false;
                break;
            case 'R':
                if (ch == 'a') state = 'V';
                else if (ch == 'b') state = 'R';
                else return false;
                break;
            case 'S':
                if (ch == 'a') state = 'T';
                else if (ch == 'b') state = 'U';
                else return false;
                break;
            case 'T':
                if (ch == 'a') state = 'T';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'U':
                if (ch == 'a') state = 'W';
                else if (ch == 'b') state = 'X';
                else return false;
                break;
            case 'V':
                if (ch == 'a') state = 'F';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'W':
                if (ch == 'a') state = 'V';
                else if (ch == 'b') state = 'U';
                else return false;
                break;
            case 'X':
                if (ch == 'a') state = 'Y';
                else if (ch == 'b') state = 'R';
                else return false;
                break;
            case 'Y':
                if (ch == 'a') state = 'T';
                else if (ch == 'b') state = 'G';
                else return false;
                break;
            case 'Z':
                state = 'Z';
                break;
        }
    }
    // Check whether the final state is accepting
    return finalStates.find(state) != string::npos;
}
// Main function
int main()
{
    string input;
    cout << "Enter a string (using a and b): ";
    cin >> input;
    if (checkDFA(input))
    {
        cout << "String Accepted!" << endl;
    }
    else
    {
        cout << "String Rejected!" << endl;
    }
    return 0;
}
