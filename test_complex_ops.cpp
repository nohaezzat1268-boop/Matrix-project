// test_complex_ops.cpp - Written by Saif
#include <iostream>
#include "Complex.h"
using namespace std;

int main() {
    Complex a(3, 4), b(1, -2);
    Complex sum = a + b;
    Complex diff = a - b;
    Complex prod = a * b;
    Complex quot = a / b;

    cout << "Sum:  " << sum.toString() << " (Expected: 4+2i)" << endl;
    cout << "Diff: " << diff.toString() << " (Expected: 2+6i)" << endl;
    cout << "Prod: " << prod.toString() << " (Expected: 11-2i)" << endl;
    cout << "Quot: " << quot.toString() << " (Expected: -1+2i)" << endl;

    if (sum.toString() == "4+2i" && diff.toString() == "2+6i" &&
        prod.toString() == "11-2i" && quot.toString() == "-1+2i") {
        cout << "PASS" << endl;
    } else {
        cout << "FAIL" << endl;
    }
    return 0;
}
