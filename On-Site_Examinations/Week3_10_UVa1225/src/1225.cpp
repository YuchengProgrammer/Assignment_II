// 115-1 CI001: C++ Programming, Laboratory (I)
// UVa 1225 - Digit Counting
// Corrected version of 1225_initial.cpp: the remaining blanks are filled in.

#include <iostream>
#include <cstring>
using namespace std;

// Q1: How many counters are needed to count digits 0 through 9?
int digi[10];

int main() {
    // Q2: What integer variables are needed?
    int l, n;

    // Q3: Read the number of test cases.
    cin >> l;

    // Q4: Repeat once for each test case.
    for (int k=0;k<l;k++) {
        // Q5: Reset all digit counters to 0 before processing a new test case.
        memset(digi, 0, sizeof(digi));

        // Q6: Read the value n.
        cin >> n;

        // Q7: Examine every integer from 1 to n.
        for (int i=1;i<=n;i++) {
            // Q8: Copy i into a temporary variable because it will be changed while extracting digits.
            int ci = i;

            // Q9: Continue until all digits have been processed.
            while (ci != 0) {
                // Q10: Find the last digit and increase the corresponding counter.
                digi[ci % 10]++;

                // Q11: Remove the last digit.
                ci /= 10;
            }
        }

        // Q12: Print the count for digit 0 first.
        cout << digi[0];

        // Q13: Print the counts for digits 1 through 9, separated by one space.
        for (int i = 1;i<10;i++)
            cout << " " << digi[i];

        // Q14: Finish this test case with a newline.
        cout << endl;
    }

    // Q15: What value should main() return on success?
    return 0;
}
