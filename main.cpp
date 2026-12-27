// main.cpp - Written by Philopateer
#include <iostream>
#include <string>
#include "Matrix.h"

using namespace std;

bool parsePositiveInt(const string& s, int& out) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    if (start == string::npos) return false;
    string t = s.substr(start, end - start + 1);
    for (size_t i = 0; i < t.length(); ++i) {
        if (t[i] < '0' || t[i] > '9') return false;
    }
    out = atoi(t.c_str());
    return (out > 0);
}

int main() {
    string line1, opLine;
    if (!getline(cin, line1)) { cout << "ERROR" << endl; return 0; }

    Matrix m1;
    if (!m1.parseMatrix(line1)) { cout << "ERROR" << endl; return 0; }

    if (!getline(cin, opLine)) { cout << "ERROR" << endl; return 0; }
    size_t s = opLine.find_first_not_of(" \t\r\n");
    size_t e = opLine.find_last_not_of(" \t\r\n");
    if (s == string::npos || e != s) { cout << "ERROR" << endl; return 0; }
    char op = opLine[s];

    Matrix res;
    if (op == '+' || op == '-' || op == '*' || op == '/') {
        string line2;
        if (!getline(cin, line2)) { cout << "ERROR" << endl; return 0; }
        Matrix m2;
        if (!m2.parseMatrix(line2)) { cout << "ERROR" << endl; return 0; }

        bool ok = false;
        if (op == '+') ok = m1.add(m2, res);
        else if (op == '-') ok = m1.subtract(m2, res);
        else if (op == '*') ok = m1.multiply(m2, res);
        else if (op == '/') ok = m1.divide(m2, res);

        if (!ok) cout << "ERROR" << endl;
        else cout << res.toString() << endl;
    }
    else if (op == '^') {
        string expLine;
        int expVal = 0;
        if (!getline(cin, expLine) || !parsePositiveInt(expLine, expVal) || !m1.power(expVal, res)) {
            cout << "ERROR" << endl;
        } else {
            cout << res.toString() << endl;
        }
    }
    else if (op == 'T') {
        res = m1.transpose();
        cout << res.toString() << endl;
    }
    else if (op == 'D') {
        Complex det;
        if (!m1.determinant(det)) cout << "ERROR" << endl;
        else cout << det.toString() << endl;
    }
    else if (op == 'I') {
        if (!m1.inverse(res)) cout << "ERROR" << endl;
        else cout << res.toString() << endl;
    }
    else {
        cout << "ERROR" << endl;
    }

    return 0;
}
