# Code Review Report: UVa 11332 - Summing Digits

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11332 (Regular)
- **Problem Title:** Summing Digits
- **Problem Link:** https://onlinejudge.org/external/113/11332.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/11332_inclass.cpp](./src/11332_inclass.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: positive integers n (up to 2,000,000,000), one per line, terminated by 0.
- Output: g(n), the digit sum applied repeatedly until a single digit remains.
- Core task: repeated digit sum.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Use the in-class worksheet (Q1-Q6): read until 0, then shrink n while it has two or more digits.
- Difficulty: how to 'add the digits' with only `/` and `%` inside one loop.

### Final Strategy

- While n >= 10, replace n by `n / 10 + n % 10` (drop the last digit, then add it back).
- This keeps the same remainder mod 9 and always shrinks n, so it ends at the same single digit as the full repeated digit sum.
- `long long` for safety; stop at 0. Edge cases: single digit, exactly 10, max input.

### Complexity Analysis

- **Time Complexity:** O(log n) per number: each step makes n about 10 times smaller
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read n
2.     IF n == 0 BREAK
3.     WHILE n >= 10
4.         n = n / 10 + n % 10
5.     PRINT n
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// No failing version: the first submission was accepted.
// See Correct Code below.
```

**Why it failed:**

- No rejected version: the in-class worksheet answer was accepted.
- My other version `11332.cpp` (written later) sums all digits with `% 10` and restarts with the sum; it gives the same answers.

### Correct Code

```cpp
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
```

**Why it works:**

- n = 10 * (n / 10) + n % 10, and 10 leaves remainder 1 mod 9, so each step keeps n mod 9 unchanged.
- The value decreases while it has two or more digits, so the loop ends at the digital root g(n).

## 6. Test Evidence

Actual results below were produced by compiling `src/11332_inclass.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>12345<br>45<br>0</code> | <code>6<br>9</code> | <code>6<br>9</code> ✅ | Sample input |
| Boundary case | <code>2000000000<br>0</code> | <code>2</code> | <code>2</code> ✅ | Max input |
| Edge case | <code>7<br>10<br>0</code> | <code>7<br>1</code> | <code>7<br>1</code> ✅ | Single digit / exactly 10 |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Worksheet: n/10 + n%10 |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Dropping the last digit and adding it back keeps the remainder mod 9.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11332 / Summing Digits | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
