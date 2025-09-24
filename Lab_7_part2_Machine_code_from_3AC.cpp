#include <bits/stdc++.h>
using namespace std;

int regCount = 0;

// Get next register name
string newReg() {
    return "R" + to_string(regCount++);
}

int main() {
    ifstream fin("three_address_code.txt"); // input file with 3AC
    string line;

    cout << "----------------------------------------------------------\n";
    cout << "   Statement\t\tTarget Code\n";
    cout << "----------------------------------------------------------\n";

    while(getline(fin, line)) {
        if(line.empty()) continue;

        cout << setw(10) << line << "\t\t";

        string lhs, rhs;
        stringstream ss(line);
        getline(ss, lhs, '=');
        getline(ss, rhs);

        lhs.erase(remove(lhs.begin(), lhs.end(), ' '), lhs.end());
        rhs.erase(remove(rhs.begin(), rhs.end(), ' '), rhs.end());

        string reg = newReg();

        if(rhs.find('+') != string::npos) {
            string a = rhs.substr(0, rhs.find('+'));
            string b = rhs.substr(rhs.find('+') + 1);
            cout << "MOV " << reg << "," << a << "\n\t\t\tADD " << reg << "," << b << endl;
        }
        else if(rhs.find('-') != string::npos) {
            string a = rhs.substr(0, rhs.find('-'));
            string b = rhs.substr(rhs.find('-') + 1);
            cout << "MOV " << reg << "," << a << "\n\t\t\tSUB " << reg << "," << b << endl;
        }
        else if(rhs.find('*') != string::npos) {
            string a = rhs.substr(0, rhs.find('*'));
            string b = rhs.substr(rhs.find('*') + 1);
            cout << "MOV " << reg << "," << a << "\n\t\t\tMUL " << reg << "," << b << endl;
        }
        else if(rhs.find('/') != string::npos) {
            string a = rhs.substr(0, rhs.find('/'));
            string b = rhs.substr(rhs.find('/') + 1);
            cout << "MOV " << reg << "," << a << "\n\t\t\tDIV " << reg << "," << b << endl;
        }
        else {
            cout << "MOV " << reg << "," << rhs << endl;
        }
    }

    fin.close();
    return 0;
}
