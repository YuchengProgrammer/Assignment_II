# Code Review Report: UVa 1225 - Digit Counting

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 1225 (Regular)
- **Problem Title:** Digit Counting
- **Problem Link:** https://onlinejudge.org/external/12/1225.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Incomplete -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/1225_initial.cpp](./src/1225_initial.cpp)
- **Source Code (Final/Accepted):** [src/1225.cpp](./src/1225.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T test cases, each a number N (1 < N < 10000).
- Imagine writing 1, 2, 3, ..., N one after another as a single string of digits.
- Output: for each case, how many times each digit 0-9 appears, on one line separated by spaces.
- Core task: count digits of every number from 1 to N.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class I used the worksheet: an array `digi[10]` as counters, reset with `memset`, then take digits off each number with `% 10` and `/ 10`.
- I filled in the structure but left Q9-Q11 blank and did not finish Q13.
- I also forgot to declare `n` and wrote `i < n`, which would skip N itself.

### Final Strategy

- For every i from 1 to N (inclusive): copy it to `ci`, then while `ci != 0` do `digi[ci % 10]++` and `ci /= 10`.
- Reset the 10 counters before each test case; print `digi[0]` then `digi[1..9]` with a leading space.
- Edge cases: N = 1, N with zeros (10, 20, 10000), several test cases in a row (counters must reset).

### Complexity Analysis

- **Time Complexity:** O(N log N) per test case (each number has at most 5 digits)
- **Space Complexity:** O(1) (10 counters)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ T
2. REPEAT T times
3.     set digi[0..9] = 0; READ N
4.     FOR i = 1..N
5.         ci = i; WHILE ci != 0: digi[ci % 10]++; ci /= 10
6.     PRINT digi[0], then " " digi[i] for i = 1..9
7.     PRINT newline
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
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
```

**Why it failed:**

- Does not compile: `n` is never declared, the `while (___)`, `digi[___]` and `___;` blanks (Q9-Q11) are empty, and the last loop `for (int i = 0;i<)` is unfinished.
- Logic errors even after the blanks: `i < n` skips N itself (for N = 1 nothing is counted), and the last loop starting at `i = 0` would print digit 0 twice.

### Correct Code

```cpp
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
```

**Why it works:**

- Every i from 1 to N is split into digits, so every digit is counted exactly once.
- `memset` resets the counters, so one test case does not leak into the next.
- The final loop starts at 1, so each of the 10 counts is printed once.

## 6. Test Evidence

Actual results below were produced by compiling `src/1225.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>2<br>3<br>13</code> | <code>0 1 1 1 0 0 0 0 0 0<br>1 6 2 2 1 1 1 1 1 1</code> | <code>0 1 1 1 0 0 0 0 0 0<br>1 6 2 2 1 1 1 1 1 1</code> ✅ | Sample input |
| Boundary case | <code>2<br>1<br>9999</code> | <code>0 1 0 0 0 0 0 0 0 0<br>2889 4000 4000 4000 4000 4000 4000 4000 4000 4000</code> | <code>0 1 0 0 0 0 0 0 0 0<br>2889 4000 4000 4000 4000 4000 4000 4000 4000 4000</code> ✅ | N = 1 and largest N |
| Edge case | <code>1<br>20</code> | <code>2 12 3 2 2 2 2 2 2 2</code> | <code>2 12 3 2 2 2 2 2 2 2</code> ✅ | Numbers containing 0 (10, 20) |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`1225_initial.cpp`) gave a compile error instead of the expected output.
- Boundary case: the initial version (`1225_initial.cpp`) gave a compile error instead of the expected output.
- Edge case: the initial version (`1225_initial.cpp`) gave a compile error instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Blanks for digit loop | `while (ci != 0)` with `% 10` and `/= 10` |
| Edge Cases | `i < n` skips N | `i <= n` includes N |
| Output Handling | Last loop unfinished, would start at 0 | Prints digi[0] then digi[1..9] |
| Complexity | Same | Same |
| Code Quality | Undeclared `n` | Compiles, all blanks filled |

### Reflection

- **Root cause:** I understood the plan (counters + digit extraction) but was not sure how to write the digit loop, and missed the off-by-one in `i < n`.
- **Lesson learned:** Check loop boundaries against the problem statement: 'from 1 to N' means `i <= N`.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 1225 / Digit Counting | Claude (Anthropic) | Found the bugs in my worksheet, filled in the remaining blanks for the corrected version, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
