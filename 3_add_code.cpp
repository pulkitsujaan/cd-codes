#include <iostream>
#include <stack>
#include <vector>
using namespace std;

int precedence(char op) {
    if(op=='+' || op=='-') return 1;
    if(op=='*' || op=='/') return 2;
    return 0;
}

bool isOperator(char c) {
    return (c=='+' || c=='-' || c=='*' || c=='/');
}

bool isValid(string exp) {
    int count = 0;
    for(char c : exp) {
        if(c=='(') count++;
        if(c==')') count--;
        if(count < 0) return false;
    }
    return count == 0;
}

string infixToPostfix(string exp) {

    stack<char> st;
    string postfix = "";

    for(char c : exp) {

        if(isalnum(c)) {
            postfix += c;
        }
        else if(c == '(') {
            st.push(c);
        }
        else if(c == ')') {
            while(!st.empty() && st.top()!='(') {
                postfix += st.top();
                st.pop();
            }
            st.pop();
        }
        else if(isOperator(c)) {
            while(!st.empty() && precedence(st.top()) >= precedence(c)) {
                postfix += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while(!st.empty()) {
        postfix += st.top();
        st.pop();
    }

    return postfix;
}

void generateTAC(string postfix) {

    stack<string> st;
    int temp = 1;

    cout << "\nThree Address Code:\n";

    for(char c : postfix) {

        if(isalnum(c)) {
            st.push(string(1,c));
        }
        else if(isOperator(c)) {

            string op2 = st.top(); st.pop();
            string op1 = st.top(); st.pop();

            string tempVar = "t" + to_string(temp++);

            cout << tempVar << " = " << op1 << " " << c << " " << op2 << endl;

            st.push(tempVar);
        }
    }
}

int main() {

    string exp;
    cout << "Enter Infix Expression: ";
    cin >> exp;

    if(!isValid(exp)) {
        cout << "Invalid Expression\n";
        return 0;
    }

    string postfix = infixToPostfix(exp);

    cout << "Postfix Expression: " << postfix << endl;

    generateTAC(postfix);

    return 0;
}