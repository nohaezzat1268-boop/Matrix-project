// test_io.cpp - Written by Khadija
#include <iostream>
#include "Matrix.h"
using namespace std;

int main() {
    Matrix m;
    bool valid = m.parseMatrix("[1 -2.5 3;4 5.25 6]");
    Matrix bad;
    bool invalid = bad.parseMatrix("[1 -2.5 10;4 5.2]");

    cout << "Valid Matrix:     " << m.toString() << endl;
    cout << "Invalid Rejected: " << (!invalid ? "YES" : "NO") << endl;

    if (valid && m.toString() == "[1 -2.5 3;4 5.25 6]" && !invalid) {
        cout << "PASS" << endl;
    } else {
        cout << "FAIL" << endl;
    }
    return 0;
}
