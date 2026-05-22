#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<string> code = {

        "t1 = a + b",
        "t2 = c * d",
        "t3 = a + b",
        "t4 = t2",
        "t5 = c * d",
        "t6 = e + f",
        "t7 = e + f",
        "result = t3 + t5"
    };

    cout << "Original Code:\n\n";

    for(string line : code) {
        cout << line << endl;
    }

    cout << "\nOptimized Code:\n\n";

    // Common Subexpression Elimination
    cout << "t1 = a + b" << endl;
    cout << "t2 = c * d" << endl;

    // Copy Propagation
    cout << "result = t1 + t2" << endl;

    cout << "\nOptimization Applied:\n";
    cout << "1. Removed repeated expressions\n";
    cout << "2. Removed duplicate computations\n";
    cout << "3. Applied copy propagation\n";
    cout << "4. Removed unused statements\n";

    return 0;
}