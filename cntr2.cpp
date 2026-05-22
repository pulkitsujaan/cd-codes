#include <iostream>
using namespace std;

int main() {

    int i = 0;
    int n = 5;
    int sum = 0;

    cout << "Execution Trace:\n\n";

L1:

    // Control Flow Condition
    if(i >= n)
        goto L2;

    // Data Flow Computation
    sum = sum + i;

    cout << "i = " << i
         << "  sum = " << sum << endl;

    // Induction Variable
    i = i + 1;

    // Loop Jump
    goto L1;

L2:

    cout << "\nFinal Sum = "
         << sum << endl;

    return 0;
}