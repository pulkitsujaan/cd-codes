#include <iostream>
#include <string>
#include <cctype>
using namespace std;

bool isKeyword(string str) {
    string keywords[] = {"int","float","if","else","while","return","for"};
    for(string k : keywords)
        if(str == k) return true;
    return false;
}

bool isValidIdentifier(string str) {

    if(str.empty()) return false;

    if(!(isalpha(str[0]) || str[0] == '_'))
        return false;

    for(char c : str) {
        if(!(isalnum(c) || c == '_'))
            return false;
    }

    if(isKeyword(str))
        return false;

    return true;
}

int main() {

    string code, line;
    cout << "Enter code (end with line 'END'):\n";

    while(true) {
        getline(cin, line);
        if(line == "END") break;
        code += line + "\n";
    }

    string result = "";
    bool singleLine = false, multiLine = false;

    for(int i = 0; i < code.length(); i++) {

        if(!multiLine && i+1 < code.length() && code[i]=='/' && code[i+1]=='/') {
            singleLine = true;
            i++;
        }
        else if(!singleLine && i+1 < code.length() && code[i]=='/' && code[i+1]=='*') {
            multiLine = true;
            i++;
        }
        else if(singleLine && code[i]=='\n') {
            singleLine = false;
            result += code[i];
        }
        else if(multiLine && i+1 < code.length() && code[i]=='*' && code[i+1]=='/') {
            multiLine = false;
            i++;
        }
        else if(!singleLine && !multiLine) {
            result += code[i];
        }
    }

    cout << "\nCode after removing comments:\n";
    cout << result << endl;

    string id;
    cout << "\nEnter identifier to check: ";
    cin >> id;

    if(isValidIdentifier(id))
        cout << "Valid Identifier\n";
    else
        cout << "Invalid Identifier\n";

    return 0;
}