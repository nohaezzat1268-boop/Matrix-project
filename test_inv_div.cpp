// test_inv_div.cpp - Written by Noha
#include <iostream>
#include "Matrix.h"
using namespace std;

int main() {
    Matrix m, inv, a, b, divRes;
    m.parseMatrix("[1 -2.5;4 5.2]");
    bool invOk = m.inverse(inv);

    a.parseMatrix("[4 6;2 8]");
    b.parseMatrix("[2 0;0 2]");
    bool divOk = a.divide(b, divRes);

    cout << "Inverse: " << inv.toString() << " (Expected: [0.3421 0.1645;-0.2632 0.0658])" << endl;
    cout << "Divide:  " << divRes.toString() << " (Expected: [2 3;1 4])" << endl;

    if (invOk && divOk && inv.toString() == "[0.3421 0.1645;-0.2632 0.0658]" &&
        divRes.toString() == "[2 3;1 4]") {
        cout << "PASS" << endl;
    } else {
        cout << "FAIL" << endl;
    }
    return 0;
}
