#include <iostream>
#include <vector>
using namespace std;

struct Symbol {
    string name;
    string type;
    string scope;
    int memory;
};

vector<Symbol> table;

void insertSymbol(string name, string type, string scope, int memory) {

    for(auto s : table) {
        if(s.name == name) {
            cout << "Identifier already exists!\n";
            return;
        }
    }

    table.push_back({name, type, scope, memory});
    cout << "Inserted successfully.\n";
}

void lookupSymbol(string name) {

    for(auto s : table) {
        if(s.name == name) {
            cout << "Found -> Name: " << s.name
                 << ", Type: " << s.type
                 << ", Scope: " << s.scope
                 << ", Memory: " << s.memory << endl;
            return;
        }
    }
    cout << "Identifier not found.\n";
}

void deleteSymbol(string name) {

    for(int i = 0; i < table.size(); i++) {
        if(table[i].name == name) {
            table.erase(table.begin() + i);
            cout << "Deleted successfully.\n";
            return;
        }
    }
    cout << "Identifier not found.\n";
}

void display() {
    cout << "\nSymbol Table:\n";
    for(auto s : table) {
        cout << s.name << " | " << s.type << " | "
             << s.scope << " | " << s.memory << endl;
    }
}

int main() {

    int choice;
    while(true) {

        cout << "\n1. Insert\n2. Lookup\n3. Delete\n4. Display\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if(choice == 5) break;

        string name, type, scope;
        int memory;

        switch(choice) {

            case 1:
                cout << "Enter name, type, scope, memory: ";
                cin >> name >> type >> scope >> memory;
                insertSymbol(name, type, scope, memory);
                break;

            case 2:
                cout << "Enter name to search: ";
                cin >> name;
                lookupSymbol(name);
                break;

            case 3:
                cout << "Enter name to delete: ";
                cin >> name;
                deleteSymbol(name);
                break;

            case 4:
                display();
                break;

            default:
                cout << "Invalid choice\n";
        }
    }

    return 0;
}