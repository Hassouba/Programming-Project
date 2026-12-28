// test_formatFloat.cpp written by Youssef Maarouf
// Tests formatFloat() with sample floating-point values including -0 and trailing zeros.
#include <iostream>
#include <string>
#include <complex>
#include <cmath>
#include <cstdlib>

using namespace std;

string formatFloat(float x) {
    if (fabs(x) < 1e-6f) x = 0.0f;
    string s = to_string(x);
    while (s.find('.') != string::npos && (s.back() == '0' || s.back() == '.')) {
        bool isDot = (s.back() == '.');
        s.pop_back();
        if (isDot) break;
    }
    if (s == "-0") s = "0";
    return s;
}

int main() {
    string e1 = "0";
    string a1 = formatFloat(-0.0f);
    cout << "Input: -0.0 | Expected: " << e1 << " | Actual: " << a1 << endl;
    if (a1 == e1) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    string e2 = "3.5";
    string a2 = formatFloat(3.500000f);
    cout << "Input: 3.500000 | Expected: " << e2 << " | Actual: " << a2 << endl;
    if (a2 == e2) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    string e3 = "-2";
    string a3 = formatFloat(-2.0f);
    cout << "Input: -2.0 | Expected: " << e3 << " | Actual: " << a3 << endl;
    if (a3 == e3) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    return 0;
}
