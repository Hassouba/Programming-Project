#include <iostream>
#include <string>
#include <complex>
#include <cmath>
#include <cstdlib>

using namespace std;

// دالة تطبع ERROR وتنهي البرنامج فوراً
void error() {
    cout << "ERROR";
    exit(0);
}

// دالة لحذف المسافات الزائدة من البداية والنهاية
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

// دالة تحول نص العنصر الواحد (حقيقي أو مركب مثل 3+2i أو -5i أو 4) إلى complex<float>
complex<float> parseElement(string t) {
    if (t.empty()) error();

    // لو مفيش حرف i يبقى رقم حقيقي عادي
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

    // لو فيه حرف i (عدد مركب)
    // نتأكد أن i هو آخر حرف
    if (t.back() != 'i' && t.back() != 'I') error();
    t.pop_back(); // نشيل حرف i

    if (t == "" || t == "+") return complex<float>(0.0f, 1.0f);
    if (t == "-") return complex<float>(0.0f, -1.0f);

    // نبحث عن آخر '+' أو '-' (غير اللي في أول النص وغير اللي بعد e/E)
    int splitPos = -1;
    for (int i = 1; i < t.size(); i++) {
        if ((t[i] == '+' || t[i] == '-') && t[i - 1] != 'e' && t[i - 1] != 'E') {
            splitPos = i;
        }
    }

    // لو مفيش جزء حقيقي (مثلاً 3i أو -2.5i)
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

    // لو فيه جزء حقيقي وتخيلي (مثلاً 3+2i أو -1.5-4i)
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

// دالة لتنسيق الرقم عند الطباعة عشان نتجنب -0
string formatFloat(float x) {
    if (fabs(x) < 1e-6f) x = 0.0f;
    string s = to_string(x);
    // حذف الأصفار الزيادة على اليمين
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

    // Constructor فاضي
    Matrix() {
        rows = 0;
        cols = 0;
    }

    // Constructor يقرأ من نص بالفورمات [1 2;3 4]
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
                    if (c == 0) error(); // صف فاضي
                    if (expectedCols == -1) expectedCols = c;
                    else if (c != expectedCols) error(); // صفوف بأحجام مختلفة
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

    // طباعة المصفوفة بنفس الفورمات بدون مسافات زيادة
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

    // 1. الجمع (+)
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

    // 2. الطرح (-)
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

    // 3. الضرب (*)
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

    // 8. القسمة (/) = المصفوفة الأولى × معكوس الثانية
    Matrix divide(Matrix m) {
        if (m.rows != m.cols) error();
        Matrix invM = m.inverse();
        return this->multiply(invM);
    }

    // 4. المدور (T)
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

    // 5. الأس (^)
    Matrix power(int x) {
        if (rows != cols || x <= 0) error();
        Matrix res = *this;
        for (int i = 1; i < x; i++) {
            res = res.multiply(*this);
        }
        return res;
    }

    // 6. المحدد (D) باستخدام Gaussian Elimination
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
            // نبحث عن أكبر عنصر في العمود لتجنب القسمة على صفر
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

    // 7. المعكوس (I) باستخدام Gauss-Jordan Elimination
    Matrix inverse() {
        if (rows != cols) error();
        int n = rows;
        complex<float> mat[100][100];
        Matrix inv;
        inv.rows = n;
        inv.cols = n;

        // ننسخ المصفوفة ونبني مصفوفة الوحدة (Identity)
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
                error(); // المصفوفة ليس لها معكوس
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

    // 8. القسمة (/) = المصفوفة الأولى × معكوس الثانية

};

int main() {
    string input1, opStr;
    if (!getline(cin, input1)) error();
    Matrix m1(input1);

    if (!getline(cin, opStr)) error();
    opStr = trim(opStr);
    if (opStr.size() != 1) error();
    char op = opStr[0];

    if (op == '+') {
        string input2;
        if (!getline(cin, input2)) error();
        Matrix m2(input2);
        m1.sum(m2).print();
    }
    else if (op == '-') {
        string input2;
        if (!getline(cin, input2)) error();
        Matrix m2(input2);
        m1.minus(m2).print();
    }
    else if (op == '*') {
        string input2;
        if (!getline(cin, input2)) error();
        Matrix m2(input2);
        m1.multiply(m2).print();
    }
    else if (op == '/') {
        string input2;
        if (!getline(cin, input2)) error();
        Matrix m2(input2);
        m1.divide(m2).print();
    }
    else if (op == '^') {
        string pStr;
        if (!getline(cin, pStr)) error();
        pStr = trim(pStr);
        if (pStr.empty()) error();
        for (int i = 0; i < pStr.size(); i++) {
            if (pStr[i] < '0' || pStr[i] > '9') error();
        }
        int p = 0;
        try {
            p = stoi(pStr);
        } catch (...) {
            error();
        }
        if (p <= 0) error();
        m1.power(p).print();
    }
    else if (op == 'T') {
        m1.transpose().print();
    }
    else if (op == 'D') {
        cout << formatComplex(m1.determinant());
    }
    else if (op == 'I') {
        m1.inverse().print();
    }
    else {
        error();
    }

    return 0;
}