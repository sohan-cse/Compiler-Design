#include <bits/stdc++.h>
using namespace std;

bool isKeyword(const string& str) {
    static vector<string> keywords = {
        "for","while","do","int","float","char","double","static",
        "switch","case","if","else","endif","then","print","return"
    };
    return find(keywords.begin(), keywords.end(), str) != keywords.end();
}

// helper functions for C++11/14/17
bool startsWith(const string &s, const string &prefix) {
    return s.size() >= prefix.size() && s.compare(0, prefix.size(), prefix) == 0;
}

bool endsWith(const string &s, const string &suffix) {
    return s.size() >= suffix.size() &&
           s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

int main() {
    cout << "Enter the program (end with $ on a new line):\n";

    string line, code;
    while (getline(cin, line)) {
        if (line == "$") break;
        code += line + "\n";
    }

    vector<string> identifiers, keywords, constants, operators, specialSymbols, comments;
    set<char> operatorSet = {'+','-','*','/','>','<','=','%'};
    set<char> specialSet = {',',';','(',')','{','}','[',']'};

    stringstream ss(code);
    string token;
    bool inComment = false;

    while (ss >> token) {
        if (startsWith(token, "/*")) {
            inComment = true;
            token.erase(0,2);
            if (endsWith(token, "*/")) {
                inComment = false;
                token = token.substr(0, token.size()-2);
            }
            if (!token.empty()) comments.push_back(token);
            continue;
        }
        if (inComment) {
            if (endsWith(token, "*/")) {
                inComment = false;
                token = token.substr(0, token.size()-2);
                if (!token.empty()) comments.push_back(token);
            } else {
                comments.push_back(token);
            }
            continue;
        }
        if (startsWith(token, "//")) {
            comments.push_back(token.substr(2));
            continue;
        }

        if (isKeyword(token)) keywords.push_back(token);
        else if (isdigit(token[0]) || 
                 (token[0]=='-' && token.size()>1 && isdigit(token[1]))) 
            constants.push_back(token);
        else if (token.size() == 1 && operatorSet.count(token[0])) 
            operators.push_back(token);
        else if (token.size() == 1 && specialSet.count(token[0])) 
            specialSymbols.push_back(token);
        else identifiers.push_back(token);
    }

    cout << "\nIdentifiers: ";
    for (auto &id : identifiers) cout << id << " ";
    cout << "\nKeywords: ";
    for (auto &kw : keywords) cout << kw << " ";
    cout << "\nConstants: ";
    for (auto &c : constants) cout << c << " ";
    cout << "\nOperators: ";
    for (auto &op : operators) cout << op << " ";
    cout << "\nSpecial Symbols: ";
    for (auto &sp : specialSymbols) cout << sp << " ";
    cout << "\nComments: ";
    for (auto &cm : comments) cout << cm << " ";
    cout << "\n";
}
