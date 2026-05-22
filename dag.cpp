#include <iostream>
#include <stack>
using namespace std;

struct Node {
    string val;
    Node *left, *right;
};

Node* newNode(string v) {
    Node* temp = new Node();
    temp->val = v;
    temp->left = temp->right = NULL;
    return temp;
}

bool isOperator(char c) {
    return c=='+' || c=='-' || c=='*' || c=='/';
}

Node* buildDAG(string postfix) {

    stack<Node*> st;

    for(char c : postfix) {

        if(isalnum(c)) {
            st.push(newNode(string(1,c)));
        }

        else {

            Node* right = st.top();
            st.pop();

            Node* left = st.top();
            st.pop();

            Node* op = newNode(string(1,c));

            op->left = left;
            op->right = right;

            st.push(op);
        }
    }

    return st.top();
}

void printTree(Node* root, int space=0) {

    if(root == NULL)
        return;

    space += 5;

    printTree(root->right, space);

    cout << endl;

    for(int i=5; i<space; i++)
        cout << " ";

    cout << root->val << endl;

    printTree(root->left, space);
}

int temp = 1;

string generateTAC(Node* root) {

    if(root->left == NULL && root->right == NULL)
        return root->val;

    string left = generateTAC(root->left);
    string right = generateTAC(root->right);

    string t = "t" + to_string(temp++);

    cout << t << " = "
         << left << " "
         << root->val << " "
         << right << endl;

    return t;
}

int main() {

    string postfix;

    cout << "Enter Postfix Expression: ";
    cin >> postfix;

    Node* root = buildDAG(postfix);

    cout << "\nDAG Structure:\n";
    printTree(root);

    cout << "\nThree Address Code:\n";
    generateTAC(root);

    return 0;
}