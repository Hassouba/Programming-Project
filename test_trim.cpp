// test_trim.cpp written by Mohamed Hassouba
// Tests trim() with leading and trailing spaces and tabs.
#include <iostream>
#include <string>
#include <complex>
#include <cmath>
#include <cstdlib>

using namespace std;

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

int main() {
    string raw = "   [1 2;3 4]  \t ";
    string expected = "[1 2;3 4]";
    string actual = trim(raw);
    cout << "Expected: " << expected << endl;
    cout << "Actual:   " << actual << endl;
    if (actual == expected) cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    return 0;
}
