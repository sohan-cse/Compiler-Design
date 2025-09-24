#include<bits/stdc++.h>
using namespace std;
bool isKeyword(string str){
    vector<string>keywords={"for","while","do","int","float","char","double","static",
        "switch","case","if","else","endif","then","print","return"};

        return find(keywords.begin(),keywords.end(),str)!=keywords.end();
}
bool startWith(string str,string pre){
    return str.size()>=pre.size() && str.compare(0,pre.size(),pre)==0;
}
bool endsWith(string str, string suf){
    return str.size()>=suf.size() && str.compare(str.size()-suf.size(),suf.size(),suf)==0;
}
int main(){
    cout<<"Enteer a program:(end with $ with a new line) :"<<endl;
    string line ,code;
    while(getline(cin,line)){
        if(line=="$")break;
        code+=line+"\n";
    }

    vector<string> identifiers,keywords,constants,operators,specialSymbol,comments;
    set<char>operatorSet={'+','-','*','/','>','<','=','%'};
    set<char>specialSet={',',';','(',')','{','}','[',']'};

    stringstream ss(code);
    string token;

    bool inComment=false;

    while(ss>>token){
        // multicomment 
        if(startWith(token,"/*")){
            inComment=true;
            token.erase(0,2);
            //for first line ending
            if(endsWith(token,"*/")){
                inComment=false;
                token=token.substr(0,token.size()-2);
            }

            if(!token.empty()){
                comments.push_back(token);
            }

            continue;
        }
        //Multiline comment part for 2nd or more line 

        if(inComment){
            if(endsWith(token,"*/")){
                inComment=false;
                token=token.substr(0,token.size()-2);
                if(!token.empty()){
                    comments.push_back(token);
                }
            }else{
                comments.push_back(token);
            }
        }

        //single line comment
        if(startWith(token,"//")){
            comments.push_back(token.substr(2));
        }

        //keyword,special char etc

        if(isKeyword(token))keywords.push_back(token);
        else if(isdigit(token[0])|| (token[0]=='-' &&token.size()>1 && isdigit(token[1]))){
            constants.push_back(token);
        }
        else if(token.size()==1 && operatorSet.count(token[0])){
            operators.push_back(token);
        }
        else if(token.size()==1 && specialSet.count(token[0])){
            specialSymbol.push_back(token);
        }else{
            identifiers.push_back(token);
        }

        cout<<"Identifiers : ";
        for (auto x: identifiers)cout<<x<<"   ";
        cout<<"\nKeywords : ";
        for (auto x: keywords)cout<<x<<"   ";
        cout<<"\nConstant : ";
        for (auto x: constants)cout<<x<<"   ";
        cout<<"\nSpecialSymbol : ";
        for (auto x: specialSymbol)cout<<x<<"   ";
        cout<<"\nOperators : ";
        for (auto x: operators)cout<<x<<"   ";
        cout<<"\nComments : ";
        for (auto x: comments)cout<<x<<"   ";
        cout<<endl;
    }
}