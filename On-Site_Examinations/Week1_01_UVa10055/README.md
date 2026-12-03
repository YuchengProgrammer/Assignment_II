# Code Review Report: UVa 10055 - Hashmat the Brave Warrior

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10055 (Regular)
- **Problem Title:** Hashmat the Brave Warrior
- **Problem Link:** https://onlinejudge.org/external/100/10055.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Compile Error -> Accepted
- **Source Code (Initial/Fail):** [src/10055_initial.cpp](./src/10055_initial.cpp)
- **Source Code (Final/Accepted):** [src/10055.cpp](./src/10055.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: many lines, each with two non-negative integers (army sizes), until EOF.
- Output: the absolute difference of the two numbers, one per line.
- Constraint: values can reach 2^32, which overflows a 32-bit `int`.
- Core task: read pairs until EOF and print |a - b|.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class I answered the worksheet questions (Q1-Q5): read two `int`s once, then loop and print the larger minus the smaller.
- Risk: I was not sure how to keep reading until the input ends (Q3), and I chose `int` for the type (Q1).
- `int` overflows near 2^32, reading only once handles just the first pair, and the loop condition was never finished.

### Final Strategy

- Store both values in `long long` and print the absolute difference.
- `long long` holds up to ~9.2e18, so 2^32 fits and the subtraction cannot overflow.
- Edge cases: a < b, a == b, values at 2^32.

### Complexity Analysis

- **Time Complexity:** O(n) for n lines
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read a, b (long long)
2.     IF a >= b THEN r = a - b ELSE r = b - a
3.     PRINT r
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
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
```

**Why it failed:**

- Does not compile: `i` is never declared and the closing `}` of `main` is missing.
- Even if it compiled: input is read only once outside the loop, `while (i < 3)` is not an EOF loop (it never ends since `i` never changes), and `int` overflows for values near 2^32 (e.g. `4294967296 0`).

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
    long long a = 0, b = 0, r = 0;
    while (cin >> a >> b) {
        if (a>=b) r = a-b;
        else r = b-a;
        cout << r << "\n";
    }
    return 0;
}
```

**Why it works:**

- `while (cin >> a >> b)` reads a new pair each time and stops at EOF (answers Q3).
- Both operands are `long long`, so the difference is exact for all inputs up to 2^32 (answers Q1).
- Subtracting the smaller from the larger always gives a non-negative result.
- A second accepted version, `uva10055.cpp`, does the same with `abs()` and fast I/O.

## 6. Test Evidence

Actual results below were produced by compiling `src/10055.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>10 12<br>10 14<br>100 200</code> | <code>2<br>4<br>100</code> | <code>2<br>4<br>100</code> ✅ | Sample input |
| Boundary case | <code>4294967296 0</code> | <code>4294967296</code> | <code>4294967296</code> ✅ | Value at 2^32 needs 64-bit |
| Edge case | <code>5 5</code> | <code>0</code> | <code>0</code> ✅ | Equal values |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`10055_initial.cpp`) gave a compile error instead of the expected output.
- Boundary case: the initial version (`10055_initial.cpp`) gave a compile error instead of the expected output.
- Edge case: the initial version (`10055_initial.cpp`) gave a compile error instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Reads once, unfinished loop | `while (cin >> a >> b)` until EOF |
| Edge Cases | `int` overflows at 2^32 | `long long` handles 2^32 |
| Output Handling | Only first pair; `endl` | Every pair; `"\n"` |
| Complexity | Same | Same |
| Code Quality | Undeclared `i`, missing `}` | Compiles, short and complete |

### Reflection

- **Root cause:** I did not know the EOF reading pattern and did not check the input range before choosing `int`.
- **Lesson learned:** `while (cin >> a >> b)` is the standard way to read until the input ends; check the maximum value before choosing a type.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10055 / Hashmat the Brave Warrior | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
