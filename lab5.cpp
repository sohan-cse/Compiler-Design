#include<bits/stdc++.h>
using namespace std;

int main(){

    vector<string >code;

    string line;

    cout<<"Enter a program (end with ctrl+d) :\n";
    while(getline(cin,line)){
        code.push_back(line);
    }

    stack<char>braces;
    int ifCount=0,elseCount=0;

    for (int i=0;i<code.size();i++){
        string s=code[i];
        stringstream ss(s);
        string word,prev="";
        int semicolonCount=0;

        while(ss>>word){
            // Detect duplicate identifier (like "int int x")
            if(!prev.empty() && prev==word){
                cout<<"Duplicate token at line "<<i+1<<endl;
            }
            // Count if-else
            if (word=="if"){
                ifCount++;
            }
            if(word=="else"){
                elseCount++;
                if(ifCount<elseCount){
                    cout<<"Unmatched else at line "<<i+1<<endl;
                }
            }
            prev=word;
        }
        //count braces
        for (char c:s){
            if(c=='{'){
                braces.push(c);
            }
            if(c=='}'){
                if(braces.empty())
                {
                    cout<<"Missmatched '}' at line "<<i+1<<endl;
                }
                else braces.pop();
            }
            if (c==';'){
                semicolonCount++;
            }
            if (semicolonCount>1){
                cout<<"Duplicate ';' at line "<<i+1<<endl;
            }
        }
    }
    if(!braces.empty()){
        cout<<"Unbalanced braces detected"<<endl;
    }

    return 0;

}