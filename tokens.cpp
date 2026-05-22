#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

bool isKeyword(string str) {
    string keywords[] = {"int","float","if","else","while","return","for"};
    for(string k : keywords)
        if(str == k) return true;
    return false;
}

bool isOperator(char c) {
    return (c=='+' || c=='-' || c=='*' || c=='/' || c=='=');
}

bool isSeparator(char c) {
    return (c==',' || c==';' || c=='(' || c==')' || c=='{' || c=='}');
}

bool isNumber(string str) {
    for(char c : str)
        if(!isdigit(c)) return false;
    return true;
}

int main() {
    string line;
    cout << "Enter a line of code:\n";
    getline(cin, line);

    int keywords=0, identifiers=0, operators=0, constants=0, separators=0;

    for(int i=0; i<line.length(); i++) {

        if(isOperator(line[i])) {
            operators++;
        }
        else if(isSeparator(line[i])) {
            separators++;
        }
    }

    stringstream ss(line);
    string word;

    while(ss >> word) {

        if(isKeyword(word)) keywords++;
        else if(isNumber(word)) constants++;
        else identifiers++;
    }

    cout << "\nKeywords: " << keywords;
    cout << "\nIdentifiers: " << identifiers;
    cout << "\nOperators: " << operators;
    cout << "\nConstants: " << constants;
    cout << "\nSeparators: " << separators;

    return 0;
}