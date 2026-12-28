// test_parseElement.cpp written by Youssef Maarouf
// Tests parseElement() with real, imaginary, and complex sample inputs.
#include <iostream>
#include <string>
#include <complex>
#include <cmath>
#include <cstdlib>

using namespace std;

void error() {
    cout << "ERROR";
    exit(0);
}

complex<float> parseElement(string t) {
    if (t.empty()) error();

    if (t.find('i') == string::npos && t.find('I') == string::npos) {
        size_t pos = 0;
        float val;
        try {
            val = stof(t, &pos);
        } catch (...) {
            error();
        }
        if (pos != t.size() || !isfinite(val)) error();
        return complex<float>(val, 0.0f);
    }

    if (t.back() != 'i' && t.back() != 'I') error();
    t.pop_back();

    if (t == "" || t == "+") return complex<float>(0.0f, 1.0f);
    if (t == "-") return complex<float>(0.0f, -1.0f);

    int splitPos = -1;
    for (int i = 1; i < t.size(); i++) {
        if ((t[i] == '+' || t[i] == '-') && t[i - 1] != 'e' && t[i - 1] != 'E') {
            splitPos = i;
        }
    }

    if (splitPos == -1) {
        size_t pos = 0;
        float imag;
        try {
            imag = stof(t, &pos);
        } catch (...) {
            error();
        }
        if (pos != t.size() || !isfinite(imag)) error();
        return complex<float>(0.0f, imag);
    }

    string realStr = t.substr(0, splitPos);
    string imagStr = t.substr(splitPos);

    size_t pos1 = 0, pos2 = 0;
    float real = 0, imag = 0;
    try {
        real = stof(realStr, &pos1);
        if (imagStr == "+") imag = 1.0f;
        else if (imagStr == "-") imag = -1.0f;
        else {
            imag = stof(imagStr, &pos2);
            if (pos2 != imagStr.size()) error();
        }
    } catch (...) {
        error();
    }
    if (pos1 != realStr.size() || !isfinite(real) || !isfinite(imag)) error();

    return complex<float>(real, imag);
}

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
    complex<float> e1(4.0f, 0.0f);
    complex<float> a1 = parseElement("4");
    cout << "Input: 4 | Expected: " << formatComplex(e1) << " | Actual: " << formatComplex(a1) << endl;
    if (abs(a1 - e1) < 1e-6f) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    complex<float> e2(3.0f, 2.0f);
    complex<float> a2 = parseElement("3+2i");
    cout << "Input: 3+2i | Expected: " << formatComplex(e2) << " | Actual: " << formatComplex(a2) << endl;
    if (abs(a2 - e2) < 1e-6f) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    complex<float> e3(0.0f, -5.0f);
    complex<float> a3 = parseElement("-5i");
    cout << "Input: -5i | Expected: " << formatComplex(e3) << " | Actual: " << formatComplex(a3) << endl;
    if (abs(a3 - e3) < 1e-6f) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    return 0;
}
