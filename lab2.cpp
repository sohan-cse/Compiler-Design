#include<bits/stdc++.h>
using namespace std;

int main(){
    cout<<"Enter line :"<<endl;
    string comment;
    getline(cin,comment);

    if (comment.size()>=2 && comment[0]=='/' && comment[1]=='/'){
        cout<<"It is a single line comment"<<endl;
    }
    else if(comment.size()>=4 && comment[0]=='/'&& comment[1]=='*' && comment[comment.size()-2]=='*' && comment[comment.size()-1]=='/'){
        cout<<"It is a multiline commment";
    }
    else{
        cout<<"It is not comment";
    }
}