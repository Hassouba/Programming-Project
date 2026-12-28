// test_formatComplex.cpp written by Youssef Maarouf
// Tests formatComplex() with real, imaginary, and complex sample inputs.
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

string formatComplex(complex<float> c) {
    float r = c.real();
    float im = c.imag();
    if (fabs(r) < 1e-6f) r = 0.0f;
    if (fabs(im) < 1e-6f) im = 0.0f;

    if (im == 0.0f) return formatFloat(r);
    if (r == 0.0f) return formatFloat(im) + "i";
    if (im > 0.0f) return formatFloat(r) + "+" + formatFloat(im) + "i";
    return formatFloat(r) + formatFloat(im) + "i";
}

int main() {
    string e1 = "3+2i";
    string a1 = formatComplex(complex<float>(3.0f, 2.0f));
    cout << "Input: (3, 2) | Expected: " << e1 << " | Actual: " << a1 << endl;
    if (a1 == e1) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    string e2 = "4-5i";
    string a2 = formatComplex(complex<float>(4.0f, -5.0f));
    cout << "Input: (4, -5) | Expected: " << e2 << " | Actual: " << a2 << endl;
    if (a2 == e2) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    string e3 = "-2.5i";
    string a3 = formatComplex(complex<float>(0.0f, -2.5f));
    cout << "Input: (0, -2.5) | Expected: " << e3 << " | Actual: " << a3 << endl;
    if (a3 == e3) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    string e4 = "7";
    string a4 = formatComplex(complex<float>(7.0f, 0.0f));
    cout << "Input: (7, 0) | Expected: " << e4 << " | Actual: " << a4 << endl;
    if (a4 == e4) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    return 0;
}
