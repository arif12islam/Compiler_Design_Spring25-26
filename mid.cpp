#include <iostream>
#include <fstream>
#include <cctype>

using namespace std;

bool isKeyword(string word) {
    return word == "int" || word == "float" || word == "if" ||
           word == "else" || word == "for" || word == "while" ||
           word == "return" || word == "cout" || word == "cin";
}

bool isOperator(char ch) {
    if (ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
        ch == '=' || ch == '<' || ch == '>' || ch == '!') {
        return true;
    }
    return false;
}

bool isSymbol(char ch) {
    if (ch == '{' || ch == '}' || ch == '(' || ch == ')' ||
        ch == '[' || ch == ']' || ch == ';' || ch == ',' ||
        ch == ':') {
        return true;
    }
    return false;
}

bool isNumber(char ch) {
    if (isdigit(ch) || ch == '.') {
        return true;
    }
    return false;
}

bool isDuplicate(string arr[], int size, string word) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == word) {
            return true;
        }
    }
    return false;
}

bool isDuplicateChar(char arr[], int size, char ch) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == ch) {
            return true;
        }
    }
    return false;
}

int main() {
    ifstream file("mycode.txt");

    if (!file) {
        cout << "File error!" << endl;
        return 1;
    }

    string keywords[100], identifiers[100], numbers[100];
    char operators[100], symbols[100];

    int k = 0, id = 0, n = 0, op = 0, sym = 0;

    char ch;
    string buffer = "";

    while (file.get(ch)) {

        if (isalpha(ch) || ch == '_') {
            buffer = ch;

            while (file.get(ch) && (isalnum(ch) || ch == '_')) {
                buffer += ch;
            }

            file.unget();

            if (isKeyword(buffer)) {
                if (!isDuplicate(keywords, k, buffer)) {
                    keywords[k++] = buffer;
                }
            } else {
                if (!isDuplicate(identifiers, id, buffer)) {
                    identifiers[id++] = buffer;
                }
            }
        }

        else if (isNumber(ch)) {
            buffer = ch;

            while (file.get(ch) && isNumber(ch)) {
                buffer += ch;
            }

            file.unget();

            if (!isDuplicate(numbers, n, buffer)) {
                numbers[n++] = buffer;
            }
        }

        else if (isOperator(ch)) {
            if (!isDuplicateChar(operators, op, ch)) {
                operators[op++] = ch;
            }
        }

        else if (isSymbol(ch)) {
            if (!isDuplicateChar(symbols, sym, ch)) {
                symbols[sym++] = ch;
            }
        }
    }

    file.close();

    cout << "Keywords: ";
    for (int i = 0; i < k; i++) {
        cout << keywords[i] << " ";
    }
    cout << endl;

    cout << "Identifiers: ";
    for (int i = 0; i < id; i++) {
        cout << identifiers[i] << " ";
    }
    cout << endl;

    cout << "Numbers: ";
    for (int i = 0; i < n; i++) {
        cout << numbers[i] << " ";
    }
    cout << endl;

    cout << "Operators: ";
    for (int i = 0; i < op; i++) {
        cout << operators[i] << " ";
    }
    cout << endl;

    cout << "Symbols: ";
    for (int i = 0; i < sym; i++) {
        cout << symbols[i] << " ";
    }
    cout << endl;

    return 0;
}
