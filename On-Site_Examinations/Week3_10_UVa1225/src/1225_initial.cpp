// 115-1 CI001: C++ Programming, Laboratory (I)
// Student ID:
// Student Name:
// Class:
//
// UVa 1225 - Digit Counting
// Try to reason from the problem statement first.

#include <iostream>
#include <cstring>
using namespace std;

// Q1: How many counters are needed to count digits 0 through 9?
int digi[10];

int main() {
    // Q2: What integer variables are needed?
    int l;

    // Q3: Read the number of test cases.
    cin >> l;

    // Q4: Repeat once for each test case.
    for (int k=0;k<l;k++) {
        // Q5: Reset all digit counters to 0 before processing a new test case.
        memset(digi, 0, sizeof(digi));

        // Q6: Read the value n.
        cin >> n;

        // Q7: Examine every integer from 1 to n.
        for (int i=1;i<n;i++) {
            // Q8: Copy i into a temporary variable because a will be changed while extracting digits.
            int ci = i;

            // Q9: Continue until all digits of a have been processed.
            while (___) {
                // Q10: Find the last digit of a and increase the corresponding counter.
                digi[___]++;

                // Q11: Remove the last digit from a.
                ___;
            }
        }

        // Q12: Print the count for digit 0 first.
        cout << digi[0];

        // Q13: Print the counts for digits 1 through 9, separated by one space.
        for (int i = 0;i<)
            cout << " " << digi[i];

        // Q14: Finish this test case with a newline.
        cout << endl;
    }

    // Q15: What value should main() return on success?
    return 0;
}

// =========================================================
// Challenge hints
// =========================================================
/*
    1. The array digi stores how many times each digit appears.
    2. There are 10 possible decimal digits, so the array needs 10 elements.
    3. Before each test case, every counter must be reset to 0.
       The original program uses: memset(digi, 0, sizeof(digi));
    4. To get the last digit of a, use: a % 10
    5. To remove the last digit, use integer division by 10: a = a / 10
    6. Continue extracting digits while a is not 0.
    7. The output for each test case must be on one line.
    8. Pay attention to these operators and functions:
           %       remainder
           /       integer division
           ++      increment by 1
           memset  set the array values

    Student reference links:
    - https://en.cppreference.com/w/cpp/string/byte/memset
    - https://en.cppreference.com/w/cpp/language/array
    - https://en.cppreference.com/w/cpp/language/while
    - https://en.cppreference.com/w/cpp/language/for
    - https://en.cppreference.com/w/cpp/language/operator_arithmetic
    - https://en.cppreference.com/w/cpp/io/basic_istream/operator_gt_gt
    - https://en.cppreference.com/w/cpp/io/basic_ostream/operator_lt_lt
    - https://en.cppreference.com/w/cpp/language/return
*/
