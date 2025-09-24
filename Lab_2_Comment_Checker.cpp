#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "Enter a line: ";
    string s;
    getline(cin, s);

    if (s.size() >= 2 && s[0] == '/' && s[1] == '/') {
        cout << "It is a single-line comment\n";
    }
    else if (s.size() >= 4 && s[0] == '/' && s[1] == '*'
             && s[s.size()-2] == '*' && s[s.size()-1] == '/') {
        cout << "It is a multi-line comment\n";
    }
    else {
        cout << "It is not a comment\n";
    }
    return 0;
}
