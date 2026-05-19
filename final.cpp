#include <iostream>
#include <string>
using namespace std;

int transition(int state, char c) {
    if (state == 0 && c == 'a') {
        return 1;
    }
    if (state == 1 && c == 'b') {
        return 1;
    }
    return 2;
}

bool accepts(string s) { 
    int state = 0;

    for (int i = 0; i < s.length(); i++) {
        state = transition(state, s[i]);
    }

    return state == 1;
}

int main() {
    string inputs[6] = {"a", "ab", "abbb", "", "ba", "aab"};

    for (int i = 0; i < 6; i++) {
        cout << "\"" << inputs[i] << "\" -> "
             << (accepts(inputs[i]) ? "ACCEPTED" : "REJECTED")
             << "\n";
    }

    return 0;
}