#include <iostream>
#include <stack>
using namespace std;

struct Node {
    char data;
    Node* left;
    Node* right;
};

Node* createNode(char c) {
    Node* n = new Node();
    n->data = c;
    n->left = n->right = NULL;
    return n;
}

bool isOperator(char c) {
    return (c=='+' || c=='-' || c=='*' || c=='/');
}

Node* constructTree(string postfix) {

    stack<Node*> st;

    for(char c : postfix) {

        if(!isOperator(c)) {
            st.push(createNode(c));
        }
        else {
            Node* right = st.top(); st.pop();
            Node* left = st.top(); st.pop();

            Node* n = createNode(c);
            n->left = left;
            n->right = right;

            st.push(n);
        }
    }

    return st.top();
}

void inorder(Node* root) {
    if(root) {
        inorder(root->left);
        cout << root->data;
        inorder(root->right);
    }
}

void preorder(Node* root) {
    if(root) {
        cout << root->data;
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node* root) {
    if(root) {
        postorder(root->left);
        postorder(root->right);
        cout << root->data;
    }
}

void displayTree(Node* root, int space=0) {
    if(root == NULL) return;

    space += 5;
    displayTree(root->right, space);

    cout << endl;
    for(int i=5; i<space; i++) cout << " ";
    cout << root->data << "\n";

    displayTree(root->left, space);
}

int precedence(char op) {
    if(op=='+' || op=='-') return 1;
    if(op=='*' || op=='/') return 2;
    return 0;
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
            while(st.top() != '(') {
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

int main() {

    string exp;
    cout << "Enter Infix Expression: ";
    cin >> exp;

    string postfix = infixToPostfix(exp);

    Node* root = constructTree(postfix);

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\nPreorder Traversal: ";
    preorder(root);

    cout << "\nPostorder Traversal: ";
    postorder(root);

    cout << "\n\nTree Structure:\n";
    displayTree(root);

    return 0;
}