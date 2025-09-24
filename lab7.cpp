#include<bits/stdc++.h>
using namespace std;

int precedence(char c){
    if(c=='*'|| c=='/')return 2;
    if(c=='+' || c=='-')return 1;

    return -1;
}

vector<string>generate3AC(string expr,string lhs){
    vector<string>code;
    stack<char>ops;
    stack<string>vals;
    int tCount=0;

    auto newTemp=[&](){return "T"+to_string(++tCount);};

    auto applyOp=[&](){
        if(ops.empty()|| vals.size()<2)return;
        string b=vals.top();vals.pop();
        string a=vals.top();vals.pop();
        char op=ops.top();ops.pop();
        string t=newTemp();
        code.push_back(t+"="+a+" "+op+" "+b);
        vals.push(t);
    };
    for(auto c: expr){
        if (isspace(c))continue;
        if(isalnum(c)){
            vals.push(string(1,c));
        }else if(c=='('){
            ops.push(c);
        }else if(c==')'){
            while(!ops.empty() && ops.top()!='('){
                applyOp();
                if(!ops.empty())ops.pop();
            }
        }else{
            while(!ops.empty() && precedence(ops.top())>=precedence(c))applyOp();
            ops.push(c);
        }
    }
    while(!ops.empty())applyOp();
    code.push_back(lhs+"="+vals.top());
    return code;
}

void generateMC(vector<string>& tac) {
    cout << "\n----- Machine Code ------\n";

    int r = 0;

    for (auto line : tac) {
        size_t eq = line.find('=');
        if (eq == string::npos) continue;

        string lhs = line.substr(0, eq);
        string rhs = line.substr(eq + 1);

        // Remove spaces for safety
        lhs.erase(remove(lhs.begin(), lhs.end(), ' '), lhs.end());
        rhs.erase(remove(rhs.begin(), rhs.end(), ' '), rhs.end());

        size_t pos = rhs.find_first_of("+-*/");
        string reg = "R" + to_string(r++);

        cout << line << endl;

        if (pos != string::npos) {
            char op = rhs[pos];
            string a = rhs.substr(0, pos);
            string b = rhs.substr(pos + 1);

            cout << "MOV " << reg << ", " << a << "\n";
            if (op == '+') cout << "ADD " << reg << ", " << b << "\n";
            if (op == '-') cout << "SUB " << reg << ", " << b << "\n";
            if (op == '*') cout << "MUL " << reg << ", " << b << "\n";
            if (op == '/') cout << "DIV " << reg << ", " << b << "\n";

            cout << "MOV " << lhs << ", " << reg << "\n";

        } else {
            cout << "MOV " << reg << ", " << rhs << "\n";
            cout << "MOV " << lhs << ", " << reg << "\n";
        }
    }
}


int main(){
    string input;
    cout<<"Enter expression(eg : w=a-b*c/d+e-f) : ";
    getline(cin,input);

    size_t eq=input.find('=');

    if (eq==string ::npos){
        cerr<<"Invalid expression";
        return 1;
    }

    string lhs=input.substr(0,eq);
    string rhs=input.substr(eq+1);

    lhs.erase(remove_if(lhs.begin(),lhs.end(),::isspace),lhs.end());
    rhs.erase(remove_if(rhs.begin(),rhs.end(),::isspace),rhs.end());

    vector<string>tac=generate3AC(rhs,lhs);
    cout<<"\n-----3AC code------\n";
    for (auto & s:tac){
        cout<<s<<endl;
    }

    generateMC(tac);


}