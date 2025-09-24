#include<bits/stdc++.h>
using namespace std;

struct Symbol{
    int id;
    string name;
    string type;
    string dataType;
    string scope;
    string value;
};

class SymbolTable{
    vector<Symbol>table;
    int nextId=1;
    public:
        void insert(string name,string type, string dataType, string scope, string value=""){
            for(auto &s: table){
                if(s.name==name && s.scope==scope){
                    cout<<"Already exist";
                    return;
                }
                
            }
            table.push_back({nextId++,name,type,dataType,scope,value});
                cout<<"Inserted";
        }

        void search(string name){
            for (auto s: table){
                if(s.name==name){
                    cout<<"Found"<<endl;
                    return;
                }
            }
            cout<<"Not found";
        }
        void update(string name, string value){
            for(auto &s: table){
                if(s.name==name ){
                    s.value=value;
                    cout<<"Updated"<<endl;
                    return;
                }
            }
            cout<<"Not found ";
        }

        void remove(string name){
            for ( int i=0;i<table.size();i++){
                if(table[i].name==name){
                    table.erase(table.begin()+i);
                    cout<<"Deleted";
                    return;
                }
            }
            cout<<"Not found";
        }
        void display(){
            cout<<"\n slNo\tName\tType\tdataType\tScope\tValue"<<endl;
            for(auto &s : table){
                cout<<s.id<<s.name<<s.type<<s.dataType<<s.scope<<s.value<<endl;
            }
        }
};


int main(){
    SymbolTable st;

    while(true){
        cout<<"\n1.Insert 2.Search 3.Update 4.Delete 5.Display 6.Exit\n";
        int choice;
        cout<<"Enter choice :";
        cin>>choice;

        string name,type,dataType,scope,value;
        switch(choice){
            case 1:
                    cout<<"Name : ";cin>>name;
                    cout<<"type : ";cin>>type;
                    cout<<"dataType : ";cin>>dataType;
                    cout<<"scope : ";cin>>scope;
                    cout<<"value : ";cin>>value;
                    st.insert(name,type,dataType,scope,value);
                    break;
            case 2: 
                    cout<<"Name :";cin>>name;
                    st.search(name);
                    break;
            case 3:
                    cout<<"Name";
                    cin>>name;
                    cout<<"new Value";cin>>value;
                    break;
            case 4:
                    cout<<"Name";cin>>name;
                    st.remove(name);
                    break;
            case 5:
                   st.display();
                   break;
            default:
                    cout<<"Invalid choice \n";


        }

    }

    return 0;
}