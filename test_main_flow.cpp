// test_main_flow.cpp - Written by Philopateer
#include <iostream>
#include <string>
#include "Matrix.h"
using namespace std;

bool parsePositiveInt(const string& s, int& out) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    if (start == string::npos) return false;
    string t = s.substr(start, end - start + 1);
    for (size_t i = 0; i < t.length(); ++i)
        if (t[i] < '0' || t[i] > '9') return false;
    out = atoi(t.c_str());
    return (out > 0);
}

int main() {
    int val1 = 0, val2 = 0;
    bool ok1 = parsePositiveInt("3", val1);
    bool ok2 = parsePositiveInt("-2", val2);

    cout << "Parse '3':  " << (ok1 ? "VALID" : "INVALID") << " (val=" << val1 << ")" << endl;
    cout << "Parse '-2': " << (!ok2 ? "REJECTED" : "ACCEPTED") << endl;

    if (ok1 && val1 == 3 && !ok2) cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    return 0;
}
