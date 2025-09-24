#include <bits/stdc++.h>
using namespace std;

int precedence(char c) {
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return -1;
}

// Generate 3-address code from expression
vector<string> generate3AC(string expr, string lhs) {
    vector<string> code;
    stack<char> ops;
    stack<string> vals;
    int tCount = 0;

    auto newTemp = [&]() { return "T" + to_string(++tCount); };

    auto applyOp = [&]() {
        if (ops.empty() || vals.size() < 2) return;
        string b = vals.top(); vals.pop();
        string a = vals.top(); vals.pop();
        char op = ops.top(); ops.pop();
        string t = newTemp();
        code.push_back(t + " = " + a + " " + op + " " + b);
        vals.push(t);
    };

    for (char c : expr) {
        if (isspace(c)) continue;
        if (isalnum(c)) {
            vals.push(string(1, c));
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (!ops.empty() && ops.top() != '(') applyOp();
            if (!ops.empty()) ops.pop();
        } else { // operator
            while (!ops.empty() && precedence(ops.top()) >= precedence(c)) applyOp();
            ops.push(c);
        }
    }
    while (!ops.empty()) applyOp();

    code.push_back(lhs + " = " + vals.top());
    return code;
}

// Generate simple machine code from 3AC
void generateMachineCode(const vector<string> &tac) {
    cout << "\n--- Machine Code ---\n";
    int r = 0;
    for (auto line : tac) {
        size_t eq = line.find('=');
        string lhs = line.substr(0, eq - 1);
        string rhs = line.substr(eq + 2);

        size_t pos = rhs.find_first_of("+-*/");
        string reg = "R" + to_string(r++);

        if (pos != string::npos) {
            char op = rhs[pos];
            string a = rhs.substr(0, pos - 1);
            string b = rhs.substr(pos + 2);
            cout << line << "\n";
            cout << "  MOV " << reg << ", " << a << "\n";
            if (op == '+') cout << "  ADD " << reg << ", " << b << "\n";
            if (op == '-') cout << "  SUB " << reg << ", " << b << "\n";
            if (op == '*') cout << "  MUL " << reg << ", " << b << "\n";
            if (op == '/') cout << "  DIV " << reg << ", " << b << "\n";
        } else {
            cout << line << "\n";
            cout << "  MOV " << reg << ", " << rhs << "\n";
        }
    }
}

int main() {
    string input;
    cout << "Enter expression (e.g. w=a-b*c/d+e-f):\n> ";
    getline(cin, input);

    size_t eq = input.find('=');
    if (eq == string::npos) {
        cerr << "Invalid expression! Must contain '='\n";
        return 1;
    }

    string lhs = input.substr(0, eq);   // no -1
    string rhs = input.substr(eq + 1);  // no +2

    // remove spaces if any
    lhs.erase(remove_if(lhs.begin(), lhs.end(), ::isspace), lhs.end());
    rhs.erase(remove_if(rhs.begin(), rhs.end(), ::isspace), rhs.end());

    // Generate TAC
    vector<string> tac = generate3AC(rhs, lhs);

    cout << "\n--- 3-Address Code ---\n";
    for (auto &s : tac) cout << s << "\n";

    // Generate machine code
    generateMachineCode(tac);

    return 0;
}

