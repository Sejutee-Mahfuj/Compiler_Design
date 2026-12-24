#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

// Keyword checking
bool isKeyword(string word) {
    string keywords[] = {
        "int", "float", "double", "char",
        "void", "if", "else", "while",
        "for", "return", "bool"
    };

    for (int i = 0; i < 11; i++) {
        if (word == keywords[i])
            return true;
    }
    return false;
}

// Operator checking
bool isOperator(string word) {
    string operators[] = {
        "+", "-", "*", "/", "%",
        "=", "==", "<", ">", "<<", ">>"
    };

    for (int i = 0; i < 11; i++) {
        if (word == operators[i])
            return true;
    }
    return false;
}

// Punctuation checking
bool isPunctuation(string word) {
    string punctuation[] = {
        ";", ",", "(", ")", "{", "}", "[", "]"
    };

    for (int i = 0; i < 8; i++) {
        if (word == punctuation[i])
            return true;
    }
    return false;
}

// Constant checking
bool isConstant(string word) {
    bool digit = false;
    bool dot = false;

    for (int i = 0; i < word.length(); i++) {
        if (word[i] >= '0' && word[i] <= '9') {
            digit = true;
        }
        else if (word[i] == '.' && !dot) {
            dot = true;
        }
        else {
            return false;
        }
    }

    return digit;
}

// Identifier checking
bool isIdentifier(string word) {
    if (word.empty())
        return false;

    if (!((word[0] >= 'A' && word[0] <= 'Z') ||
          (word[0] >= 'a' && word[0] <= 'z') ||
          word[0] == '_'))
        return false;

    for (int i = 1; i < word.length(); i++) {
        if (!((word[i] >= 'A' && word[i] <= 'Z') ||
              (word[i] >= 'a' && word[i] <= 'z') ||
              (word[i] >= '0' && word[i] <= '9') ||
              word[i] == '_'))
            return false;
    }

    return true;
}

int main() {

    ifstream file("hello.txt");

    if (!file) {
        cout << "File not found!";
        return 0;
    }

    string name[50], type[50], value[50];
    int count = 0;

    string line;

    while (getline(file, line)) {

        stringstream ss(line);
        string word;
        string tokens[100];
        int n = 0;

        // Tokenization
        while (ss >> word) {

            // Join string literals containing spaces
            if (word[0] == '"' && word.back() != '"') {
                string temp;

                while (ss >> temp) {
                    word += " " + temp;

                    if (temp.back() == '"')
                        break;
                }
            }

            tokens[n++] = word;
        }

        cout << "\nTokens:\n";

        // Token identification
        for (int i = 0; i < n; i++) {

            word = tokens[i];

            if (isKeyword(word))
                cout << word << " : Keyword" << endl;

            else if (isOperator(word))
                cout << word << " : Operator" << endl;

            else if (isPunctuation(word))
                cout << word << " : Punctuation" << endl;

            else if (word[0] == '"' && word.back() == '"')
                cout << word << " : String Literal" << endl;

            else if (isConstant(word))
                cout << word << " : Constant" << endl;

            else if (isIdentifier(word))
                cout << word << " : Identifier" << endl;

            else
                cout << word << " : Unknown" << endl;


            // Symbol Table: Declaration
            if (isKeyword(word) &&
                (word == "int" || word == "float" ||
                 word == "double" || word == "char")) {

                if (i + 1 < n && isIdentifier(tokens[i + 1])) {

                    name[count] = tokens[i + 1];
                    type[count] = word;
                    value[count] = "Not Assigned";

                    count++;
                }
            }

            // Symbol Table: Assignment
            if (isIdentifier(word) &&
                i + 2 < n && tokens[i + 1] == "=") {

                for (int j = 0; j < count; j++) {

                    if (name[j] == word) {
                        value[j] = tokens[i + 2];
                    }
                }
            }
        }
    }

    // Display Symbol Table
    cout << "\n\n===== SYMBOL TABLE =====\n";

    cout << "Name\tType\tValue\n";

    for (int i = 0; i < count; i++) {
        cout << name[i] << "\t"
             << type[i] << "\t"
             << value[i] << endl;
    }

    file.close();

    return 0;
}
