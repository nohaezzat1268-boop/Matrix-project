// test_mul_det.cpp - Written by Lama
#include <iostream>
#include "Matrix.h"
using namespace std;

int main() {
    Matrix m, powRes;
    Complex det;
    m.parseMatrix("[1 -2.5;4 5.2]");

    bool pOk = m.power(2, powRes);
    bool dOk = m.determinant(det);

    cout << "Power^2: " << powRes.toString() << " (Expected: [-9 -15.5;24.8 17.04])" << endl;
    cout << "Det:     " << det.toString() << " (Expected: 15.2)" << endl;

    if (pOk && dOk && powRes.toString() == "[-9 -15.5;24.8 17.04]" && det.toString() == "15.2") {
        cout << "PASS" << endl;
    } else {
        cout << "FAIL" << endl;
    }
    return 0;
}
