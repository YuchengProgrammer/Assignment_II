// 115-1 CI001: C++ Programming, Laboratory (I)
// Student ID:
// Student Name:
// Class:
//
// UVa 11332 - Summing Digits
// Try to reason from the problem statement first.

#include <iostream>
using namespace std;

int main()
{
    // Q1: What type of variable is used to store the input number?
    long long n;

    // Q2: Keep reading numbers until the input ends.
    while (cin >> n)
    {
        // Q3: What should the program do if the input number is 0?
        if (n == 0)
            break;

        // Q4: Continue processing while n has at least two digits.
        while (n >= 10)
        {
            // Q5: Reduce the number by adding the digits of n.
            // Hint:
            // n / 10 removes the last digit.
            // n % 10 gets the last digit.
            n = (n / 10) + (n % 10);
        }

        // Q6: Print the final one-digit result.
        cout << n << endl;
    }

    return 0;
}

// =========================================================
// Challenge hints
// =========================================================
/*

    1. The program repeatedly reads number n.
    2. If n is 0, the program should stop.
    3. A number has more than one digit when n >= 10
    4. Integer division by 10 removes the last digit.
    5. The remainder after division by 10 gives the last digit.
    6. Pay attention to these operators:

           /  integer division
           %  remainder
           == equal to
           >= greater than or equal to
    Student reference links:

    - https://en.cppreference.com/w/cpp/language/while
    - https://en.cppreference.com/w/cpp/language/if
    - https://en.cppreference.com/w/cpp/language/operator_arithmetic
    - https://en.cppreference.com/w/cpp/io/basic_istream/operator_gt_gt
    - https://en.cppreference.com/w/cpp/io/basic_ostream/operator_lt_lt
    - https://en.cppreference.com/w/cpp/language/break
    - https://en.cppreference.com/w/cpp/language/return

*/
