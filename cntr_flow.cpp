#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<string> code = {

        "1. i = 0",
        "2. sum = 0",
        "3. L1: if(i >= n) goto L2",
        "4. sum = sum + i",
        "5. i = i + 1",
        "6. goto L1",
        "7. L2: print(sum)"
    };

    cout << "Pseudo Code:\n\n";

    for(string line : code) {
        cout << line << endl;
    }

    cout << "\nBasic Blocks:\n\n";

    cout << "B1:\n";
    cout << "i = 0\n";
    cout << "sum = 0\n\n";

    cout << "B2:\n";
    cout << "L1: if(i >= n) goto L2\n\n";

    cout << "B3:\n";
    cout << "sum = sum + i\n";
    cout << "i = i + 1\n";
    cout << "goto L1\n\n";

    cout << "B4:\n";
    cout << "L2: print(sum)\n";

    cout << "\nControl Flow:\n\n";

    cout << "B1 -> B2\n";
    cout << "B2(TRUE) -> B4\n";
    cout << "B2(FALSE) -> B3\n";
    cout << "B3 -> B2\n";

    cout << "\nData Flow Analysis:\n\n";

    cout << "Live Variables in B2 : i, n, sum\n";
    cout << "Live Variables in B3 : i, sum\n";

    cout << "\nLoop Optimization:\n";
    cout << "Variable i acts as induction variable\n";
    cout << "Loop repeatedly updates sum\n";

    return 0;
}