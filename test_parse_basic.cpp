// test_parse_basic.cpp - Written by Jana
#include <iostream>
#include "Matrix.h"
using namespace std;

int main() {
    Complex c;
    bool cOk = Complex::parseComplex("-3.5+2i", c);

    Matrix m1, m2, sum, tr;
    m1.parseMatrix("[1 -2.5;4 5.2]");
    m2.parseMatrix("[3 4.5;-1 0.8]");
    m1.add(m2, sum);
    tr = m1.transpose();

    cout << "Parsed Complex: " << c.toString() << " (Expected: -3.5+2i)" << endl;
    cout << "Add Result:     " << sum.toString() << " (Expected: [4 2;3 6])" << endl;
    cout << "Transpose:      " << tr.toString() << " (Expected: [1 4;-2.5 5.2])" << endl;

    if (cOk && c.toString() == "-3.5+2i" &&
        sum.toString() == "[4 2;3 6]" && tr.toString() == "[1 4;-2.5 5.2]") {
        cout << "PASS" << endl;
    } else {
        cout << "FAIL" << endl;
    }
    return 0;
}
