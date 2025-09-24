#include <bits/stdc++.h>
using namespace std;

struct Symbol {
    int id;
    string name;
    string type;      // var or func
    string dataType;
    string scope;
    string value;
};

class SymbolTable {
    vector<Symbol> table;
    int nextId = 1;

public:
    void insert(string name, string type, string dataType, string scope, string value = "") {
        for (auto &s : table) {
            if (s.name == name && s.scope == scope) {
                cout << "❌ Already exists in this scope!\n";
                return;
            }
        }
        table.push_back({nextId++, name, type, dataType, scope, value});
        cout << "✅ Inserted!\n";
    }

    void search(string name) {
        for (auto &s : table) {
            if (s.name == name) {
                cout << "Found: " << s.name << " (" << s.dataType << ", " << s.scope << ")\n";
                return;
            }
        }
        cout << "❌ Not found!\n";
    }

    void update(string name, string newValue) {
        for (auto &s : table) {
            if (s.name == name) {
                s.value = newValue;
                cout << "✅ Updated!\n";
                return;
            }
        }
        cout << "❌ Not found!\n";
    }

    void remove(string name) {
        for (int i = 0; i < (int)table.size(); i++) {
            if (table[i].name == name) {
                table.erase(table.begin() + i);
                cout << "✅ Deleted!\n";
                return;
            }
        }
        cout << "❌ Not found!\n";
    }

    void display() {
        cout << "\nSlNo\tName\tType\tDataType\tScope\tValue\n";
        for (auto &s : table) {
            cout << s.id << "\t" << s.name << "\t" << s.type << "\t"
                 << s.dataType << "\t\t" << s.scope << "\t" << s.value << "\n";
        }
    }
};

int main() {
    SymbolTable st;
   
    while (true) {

        cout << "\n1.Insert  2.Search  3.Update  4.Delete  5.Display  6.Exit\n";
         int choice;
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 6) break;

        string name, type, dataType, scope, value;
        switch (choice) {
            case 1:
                cout << "Name: "; cin >> name;
                cout << "Type(var/func): "; cin >> type;
                cout << "DataType: "; cin >> dataType;
                cout << "Scope: "; cin >> scope;
                cout << "Value: "; cin >> value;
                st.insert(name, type, dataType, scope, value);
                break;
            case 2:
                cout << "Name: "; cin >> name;
                st.search(name);
                break;
            case 3:
                cout << "Name: "; cin >> name;
                cout << "New Value: "; cin >> value;
                st.update(name, value);
                break;
            case 4:
                cout << "Name: "; cin >> name;
                st.remove(name);
                break;
            case 5:
                st.display();
                break;
            default:
                cout << "❌ Invalid choice!\n";
        }
    }
    return 0;
}
