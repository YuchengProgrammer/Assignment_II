# Code Review Report: UVa 10300 - Ecological Premium

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10300 (Bonus)
- **Problem Title:** Ecological Premium
- **Problem Link:** https://onlinejudge.org/external/103/10300.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Incomplete -> Revised (Accepted on sample tests)
- **Source Code (Initial/Fail):** [src/10300_initial.cpp](./src/10300_initial.cpp)
- **Source Code (Final/Accepted):** [src/10300.cpp](./src/10300.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: n test cases; each starts with f (number of farmers), then f lines of three numbers: farm size, number of animals, environment-friendliness.
- Output: one line per test case with the total premium paid to all farmers.
- Rule: one farmer's premium = (size / animals) * friendliness * animals.
- Constraint: all values are at most 100000, so the total can exceed `int`.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class I got the fill-in-the-blank worksheet (Q1-Q9) but left every blank empty.
- Difficulty: the premium formula looks like it needs division and floating point.
- An empty worksheet cannot compile or produce any output.

### Final Strategy

- Two nested loops: outer over test cases, inner over farmers; reset `total` to 0 for each test case.
- Simplify the formula: (size / animals) * env * animals = size * env, so `animals` is read but not used and no division is needed.
- Use `long long` because 20 farmers * 100000 * 100000 overflows `int`.
- Edge cases: env = 0 (premium 0), maximum values.

### Complexity Analysis

- **Time Complexity:** O(total number of farmers)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ n
2. FOR i = 1..n
3.     READ f; total = 0
4.     FOR j = 1..f
5.         READ size, animals, env
6.         total += size * env
7.     PRINT total
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;

int main() {
    // Q1: How many test cases are there?
    // Q2: What variable should be used to store the total premium?
    ________________________________;

    // Q3: How do we process each test case?
    for (______________________________) {
        // Q4: How many farmers are in this test case?
        ________________________________;

        // Q5: What should the total be initialized to?
        ________________________________;

        // Q6: How do we read each farmer's size, animals, and environment value?
        for (______________________________) {
            ________________________________;
            cin >> ___________________________;

            // Q7: What is the simplified formula for the premium of one farmer?
            total += ___________________________;
        }

        // Q8: What should be printed after each test case?
        cout << ___________________________ << endl;
    }

    // Q9: What value should the program return on success?
    return __________________;
}
```

**Why it failed:**

- Incomplete: every blank (`____`) of the worksheet was left empty, so it does not compile.
- Missing parts: reading n and f, the two loops, resetting `total`, the simplified formula, and the output.

### Correct Code

```cpp
#include <iostream>
using namespace std;

int main() {
    // Q1: How many test cases are there?
    // Q2: What variable should be used to store the total premium?
    int n;
    long long total;
    cin >> n;

    // Q3: How do we process each test case?
    for (int i = 0; i < n; i++) {
        // Q4: How many farmers are in this test case?
        int f;
        cin >> f;

        // Q5: What should the total be initialized to?
        total = 0;

        // Q6: How do we read each farmer's size, animals, and environment value?
        for (int j = 0; j < f; j++) {
            long long size, animals, env;
            cin >> size >> animals >> env;

            // Q7: What is the simplified formula for the premium of one farmer?
            total += size * env;
        }

        // Q8: What should be printed after each test case?
        cout << total << endl;
    }

    // Q9: What value should the program return on success?
    return 0;
}
```

**Why it works:**

- The `animals` terms cancel, so `size * env` is exactly the premium, with no division rounding error.
- `total` is reset per test case, and `long long` holds the largest possible sum (2e11).

## 6. Test Evidence

Actual results below were produced by compiling `src/10300.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>3<br>5<br>1 1 1<br>2 2 2<br>3 3 3<br>2 3 4<br>8 9 2<br>3<br>9 1 8<br>6 12 1<br>8 1 1<br>3<br>10 30 40<br>9 8 5<br>100 1000 70</code> | <code>38<br>86<br>7445</code> | <code>38<br>86<br>7445</code> ✅ | Sample input |
| Boundary case | <code>1<br>1<br>100000 1 100000</code> | <code>10000000000</code> | <code>10000000000</code> ✅ | Max values need `long long` |
| Edge case | <code>1<br>2<br>7 5 0<br>3 9 2</code> | <code>6</code> | <code>6</code> ✅ | env = 0 and animals > size |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`10300_initial.cpp`) gave a compile error instead of the expected output.
- Boundary case: the initial version (`10300_initial.cpp`) gave a compile error instead of the expected output.
- Edge case: the initial version (`10300_initial.cpp`) gave a compile error instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | All blanks empty | Nested loops, size * env |
| Edge Cases | None handled | `long long`, reset per case |
| Output Handling | No output | One total per case |
| Complexity | Same | Same |
| Code Quality | Does not compile | Complete worksheet answers |

### Reflection

- **Root cause:** I did not see in class that the formula simplifies, so I did not know what to write in the blanks.
- **Lesson learned:** Simplify the math before coding: the `animals` terms cancel out.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10300 / Ecological Premium | Claude (Anthropic) | Filled in the blank in-class worksheet to make the corrected version, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
