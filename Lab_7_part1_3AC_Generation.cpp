#include <bits/stdc++.h>
using namespace std;

int tempCount = 0;

// Function to create a new temporary variable
string newTemp() {
    return "T" + to_string(++tempCount);
}

// Function to generate 3-address code for an expression
void generate3AC(string expr, string result) {
    stack<char> op;
    stack<string> val;

    auto precedence = [](char c) {
        if(c == '*' || c == '/') return 2;
        if(c == '+' || c == '-') return 1;
        return -1;
    };

    for(int i=0; i<expr.size(); i++) {
        char c = expr[i];
        if(isalpha(c)) {
            string s(1, c);
            val.push(s);
        } else if(c == '(') {
            op.push(c);
        } else if(c == ')') {
            while(!op.empty() && op.top() != '(') {
                string b = val.top(); val.pop();
                string a = val.top(); val.pop();
                char oper = op.top(); op.pop();

                string t = newTemp();
                cout << t << " = " << a << " " << oper << " " << b << endl;
                val.push(t);
            }
            op.pop();
        } else { // operator
            while(!op.empty() && precedence(op.top()) >= precedence(c)) {
                string b = val.top(); val.pop();
                string a = val.top(); val.pop();
                char oper = op.top(); op.pop();

                string t = newTemp();
                cout << t << " = " << a << " " << oper << " " << b << endl;
                val.push(t);
            }
            op.push(c);
        }
    }

    while(!op.empty()) {
        string b = val.top(); val.pop();
        string a = val.top(); val.pop();
        char oper = op.top(); op.pop();

        string t = newTemp();
        cout << t << " = " << a << " " << oper << " " << b << endl;
        val.push(t);
    }

    cout << result << " = " << val.top() << endl;
}

int main() {
    string expr = "a-b*c/d+e-f"; 
    string result = "w";

    cout << "3-Address Code for expression: " << result << " = " << expr << "\n";
    generate3AC(expr, result);

    return 0;
}
