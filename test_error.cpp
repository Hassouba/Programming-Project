// test_error.cpp written by Omar Kassim
// Tests error() by verifying it prints ERROR and terminates the program.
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

int main() {
    cout << "Expected output: ERROR" << endl;
    cout << "Actual output:   ";
    error();
    return 0;
}
