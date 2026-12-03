#include <iostream>
using namespace std;
int main() {
    int num1 = 0, num2 = 0;
    int n1 = 0;
    int n2 = 0;
    int carry, c;    
    while (cin >> num1 >> num2 && (num1 != 0 || num2 != 0)) { //(判斷 && (條件1||條件2))
        carry = 0; //進位次數
        c = 0; // c進位+1
        while (num1 != 0 || num2 != 0) {
            n1 = num1%10;
            num1 /= 10;
            n2 = num2%10;
            num2 /= 10;
            if ((n1 + n2 +c)>9) {
                carry += 1;
                c = 1;
            }else {
                c = 0;
            }
        }
        if (carry == 0) cout << "No carry operation." << "\n";
        else if (carry == 1) cout << carry << " carry operation." << "\n";
        else cout << carry << " carry operations." << "\n";
    }
    return 0;
}