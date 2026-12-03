#include <iostream>
using namespace std;

int main() {
    // Q1: What type should be used for very large integers? int
    // Q2: What are the two values to read each time? num1 num2
    int num1 = 0;
    int num2 = 0;
    cin >> num1, cin >> num2;
    // Q3: How do we continue reading until the input ends?
     while ( i < 3)  {
        // Q4: Which value is larger?
        if ( num1 > num2) {
            cout << num1 - num2 << endl;
        } else {
            cout << num2 - num1 << endl;
        }
    }

    // Q5: What value should the program return on success?
    return 0;
