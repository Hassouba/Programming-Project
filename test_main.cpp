// test_main.cpp written by Omar Kassim
// Tests the main() calculator operation dispatch with sample inputs.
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

string trim(string s) {
    int start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    int end = s.size() - 1;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' || s[end] == '\n')) {
        end--;
    }
    if (start > end) return "";
    return s.substr(start, end - start + 1);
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

class Matrix {
public:
    int rows;
    int cols;
    complex<float> a[100][100];

    Matrix() {
        rows = 0;
        cols = 0;
    }

    Matrix(string s) {
        s = trim(s);
        if (s.size() < 2 || s.front() != '[' || s.back() != ']') {
            error();
        }

        int r = 0, c = 0;
        int expectedCols = -1;
        string token = "";

        for (int i = 1; i < s.size(); i++) {
            char ch = s[i];
            if (ch == ' ' || ch == '\t' || ch == ';' || ch == ']') {
                if (token != "") {
                    if (r >= 100 || c >= 100) error();
                    a[r][c] = parseElement(token);
                    c++;
                    token = "";
                }
                if (ch == ';' || ch == ']') {
                    if (c == 0) error();
                    if (expectedCols == -1) expectedCols = c;
                    else if (c != expectedCols) error();
                    r++;
                    if (ch == ';') c = 0;
                }
            } else {
                token += ch;
            }
        }

        if (r == 0 || expectedCols <= 0) error();
        rows = r;
        cols = expectedCols;
    }

    void print() {
        cout << "[";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << formatComplex(a[i][j]);
                if (j < cols - 1) cout << " ";
            }
            if (i < rows - 1) cout << ";";
        }
        cout << "]";
    }

    Matrix sum(const Matrix& m) {
        if (rows != m.rows || cols != m.cols) error();
        Matrix res;
        res.rows = rows;
        res.cols = cols;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                res.a[i][j] = a[i][j] + m.a[i][j];
            }
        }
        return res;
    }

    Matrix minus(const Matrix& m) {
        if (rows != m.rows || cols != m.cols) error();
        Matrix res;
        res.rows = rows;
        res.cols = cols;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                res.a[i][j] = a[i][j] - m.a[i][j];
            }
        }
        return res;
    }

    Matrix multiply(const Matrix& m) {
        if (cols != m.rows) error();
        Matrix res;
        res.rows = rows;
        res.cols = m.cols;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < m.cols; j++) {
                complex<float> s(0.0f, 0.0f);
                for (int k = 0; k < cols; k++) {
                    s += a[i][k] * m.a[k][j];
                }
                res.a[i][j] = s;
            }
        }
        return res;
    }

    Matrix divide(Matrix m) {
        if (m.rows != m.cols) error();
        Matrix invM = m.inverse();
        return this->multiply(invM);
    }

    Matrix transpose() {
        Matrix res;
        res.rows = cols;
        res.cols = rows;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                res.a[j][i] = a[i][j];
            }
        }
        return res;
    }

    Matrix power(int x) {
        if (rows != cols || x <= 0) error();
        Matrix res = *this;
        for (int i = 1; i < x; i++) {
            res = res.multiply(*this);
        }
        return res;
    }

    complex<float> determinant() {
        if (rows != cols) error();
        int n = rows;
        complex<float> temp[100][100];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                temp[i][j] = a[i][j];
            }
        }

        complex<float> det(1.0f, 0.0f);
        for (int i = 0; i < n; i++) {
            int pivot = i;
            for (int k = i + 1; k < n; k++) {
                if (abs(temp[k][i]) > abs(temp[pivot][i])) {
                    pivot = k;
                }
            }
            if (abs(temp[pivot][i]) < 1e-6f) {
                return complex<float>(0.0f, 0.0f);
            }
            if (pivot != i) {
                for (int j = 0; j < n; j++) {
                    swap(temp[i][j], temp[pivot][j]);
                }
                det = -det;
            }
            det *= temp[i][i];
            for (int k = i + 1; k < n; k++) {
                complex<float> factor = temp[k][i] / temp[i][i];
                for (int j = i; j < n; j++) {
                    temp[k][j] -= factor * temp[i][j];
                }
            }
        }
        return det;
    }

    Matrix inverse() {
        if (rows != cols) error();
        int n = rows;
        complex<float> mat[100][100];
        Matrix inv;
        inv.rows = n;
        inv.cols = n;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                mat[i][j] = a[i][j];
                inv.a[i][j] = (i == j) ? complex<float>(1.0f, 0.0f) : complex<float>(0.0f, 0.0f);
            }
        }

        for (int i = 0; i < n; i++) {
            int pivot = i;
            for (int k = i + 1; k < n; k++) {
                if (abs(mat[k][i]) > abs(mat[pivot][i])) {
                    pivot = k;
                }
            }
            if (abs(mat[pivot][i]) < 1e-6f) {
                error();
            }
            if (pivot != i) {
                for (int j = 0; j < n; j++) {
                    swap(mat[i][j], mat[pivot][j]);
                    swap(inv.a[i][j], inv.a[pivot][j]);
                }
            }
            complex<float> div = mat[i][i];
            for (int j = 0; j < n; j++) {
                mat[i][j] /= div;
                inv.a[i][j] /= div;
            }
            for (int k = 0; k < n; k++) {
                if (k != i) {
                    complex<float> factor = mat[k][i];
                    for (int j = 0; j < n; j++) {
                        mat[k][j] -= factor * mat[i][j];
                        inv.a[k][j] -= factor * inv.a[i][j];
                    }
                }
            }
        }
        return inv;
    }
};

bool areEqual(const Matrix& m1, const Matrix& m2) {
    if (m1.rows != m2.rows || m1.cols != m2.cols) return false;
    for (int i = 0; i < m1.rows; i++) {
        for (int j = 0; j < m1.cols; j++) {
            if (abs(m1.a[i][j] - m2.a[i][j]) > 1e-5f) {
                return false;
            }
        }
    }
    return true;
}

Matrix runMatrixOp(string input1, string opStr, string input2 = "", string pStr = "") {
    Matrix m1(input1);
    opStr = trim(opStr);
    if (opStr.size() != 1) error();
    char op = opStr[0];

    if (op == '+') {
        Matrix m2(input2);
        return m1.sum(m2);
    } else if (op == '-') {
        Matrix m2(input2);
        return m1.minus(m2);
    } else if (op == '*') {
        Matrix m2(input2);
        return m1.multiply(m2);
    } else if (op == '/') {
        Matrix m2(input2);
        return m1.divide(m2);
    } else if (op == '^') {
        int p = stoi(trim(pStr));
        return m1.power(p);
    } else if (op == 'T') {
        return m1.transpose();
    } else if (op == 'I') {
        return m1.inverse();
    }
    error();
    return m1;
}

int main() {
    Matrix expAdd("[6 8;10 12]");
    Matrix actAdd = runMatrixOp("[1 2;3 4]", "+", "[5 6;7 8]");
    cout << "Operation: [1 2;3 4] + [5 6;7 8]" << endl;
    cout << "Expected: "; expAdd.print(); cout << endl;
    cout << "Actual:   "; actAdd.print(); cout << endl;
    if (areEqual(actAdd, expAdd)) cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    cout << endl;

    Matrix expT("[1 4;-2.5 5.2]");
    Matrix actT = runMatrixOp("[1 -2.5;4 5.2]", "T");
    cout << "Operation: [1 -2.5;4 5.2] T" << endl;
    cout << "Expected: "; expT.print(); cout << endl;
    cout << "Actual:   "; actT.print(); cout << endl;
    if (areEqual(actT, expT)) cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    cout << endl;

    Matrix mDet("[1 2;3 4]");
    complex<float> expD(-2.0f, 0.0f);
    complex<float> actD = mDet.determinant();
    cout << "Operation: [1 2;3 4] D" << endl;
    cout << "Expected: " << formatComplex(expD) << endl;
    cout << "Actual:   " << formatComplex(actD) << endl;
    if (abs(actD - expD) < 1e-5f) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    return 0;
}
