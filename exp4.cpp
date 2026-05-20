#include <iostream>
#include <stack>
using namespace std;

struct NFA {
    int start;
    int end;
};

int state = 0;

NFA createSymbol(char c) {
    NFA n;
    n.start = state++;
    n.end = state++;
    cout << n.start << " --" << c << "--> " << n.end << endl;
    return n;
}

NFA concatenate(NFA a, NFA b) {
    cout << a.end << " --ε--> " << b.start << endl;
    NFA n;
    n.start = a.start;
    n.end = b.end;
    return n;
}

NFA unionOp(NFA a, NFA b) {
    NFA n;
    n.start = state++;
    n.end = state++;

    cout << n.start << " --ε--> " << a.start << endl;
    cout << n.start << " --ε--> " << b.start << endl;
    cout << a.end << " --ε--> " << n.end << endl;
    cout << b.end << " --ε--> " << n.end << endl;

    return n;
}

NFA kleeneStar(NFA a) {
    NFA n;
    n.start = state++;
    n.end = state++;

    cout << n.start << " --ε--> " << a.start << endl;
    cout << a.end << " --ε--> " << a.start << endl;
    cout << a.end << " --ε--> " << n.end << endl;
    cout << n.start << " --ε--> " << n.end << endl;

    return n;
}

int main() {
    string re;
    cout << "Enter Regular Expression: ";
    cin >> re;

    stack<NFA> st;

    for(char c : re) {
        if(c == '*') {
            NFA a = st.top(); st.pop();
            st.push(kleeneStar(a));
        }
        else if(c == '.') {
            NFA b = st.top(); st.pop();
            NFA a = st.top(); st.pop();
            st.push(concatenate(a,b));
        }
        else if(c == '|') {
            NFA b = st.top(); st.pop();
            NFA a = st.top(); st.pop();
            st.push(unionOp(a,b));
        }
        else {
            st.push(createSymbol(c));
        }
    }

    NFA result = st.top();
    cout << "Start State: " << result.start << endl;
    cout << "Final State: " << result.end << endl;

    return 0;
}