# Code Review Report: UVa 11172 - Relational Operators

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11172 (Regular)
- **Problem Title:** Relational Operators
- **Problem Link:** https://onlinejudge.org/external/111/11172.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Accepted
- **Source Code (Initial/Fail):** [src/11172_initial.cpp](./src/11172_initial.cpp)
- **Source Code (Final/Accepted):** [src/11172.cpp](./src/11172.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T, then T lines with two integers a and b.
- Output: `<`, `>` or `=` per line describing a vs b.
- Core task: a three-way comparison per test case.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class: a simple if / else if / else chain inside `for (int i; i < t; i++)`.
- The comparison logic was right, but the loop counter `i` was never initialized.
- A second attempt (`uva11172.cpp`, written in CPeditor) fixed the loop but forgot the newline after `=`.

### Final Strategy

- Compare a and b and print exactly one symbol followed by a newline for every branch.
- Use `long long` for safety against large values.
- Edge cases: equal values, negative values.

### Complexity Analysis

- **Time Complexity:** O(T)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ T
2. REPEAT T times
3.     READ a, b
4.     IF a > b PRINT ">" ELSE IF a == b PRINT "=" ELSE PRINT "<"
5.     PRINT newline
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main() {
    int t = 0;
    int a, b;
    cin >> t;
    for (int i;i<t;i++){
        cin >> a >> b;
        if (a<b){
            cout << "<\n";
        }else if (a==b){
            cout << "=\n";
        }else {
            cout << ">\n";
        }
    }
	return 0;
}
```

**Why it failed:**

- `for (int i; i < t; i++)`: `i` is not initialized, so its starting value is garbage (undefined behavior).
- Reproduced locally: compiled with `g++ -O0`, the sample input printed **nothing** (the garbage `i` was already >= t); with `-O2` it happened to work. The result depends on the compiler, so the judge can give Wrong Answer.
- The second attempt `uva11172.cpp` printed `"="` without `"\n"`, so `2 / 5 5 / 1 2` gives `=<` on one line.

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
    int t = 0;
    long long a, b;
    cin >> t;
    for (int i=0;i<t;i++) {
        cin >> a >> b;
        if (a>b) {
            cout << ">" << "\n";
        } else if (a==b) {
            cout << "=" << "\n";
        } else cout << "<" << "\n";
    }
    return 0;
}
```

**Why it works:**

- `for (int i = 0; i < t; i++)` always runs exactly t times.
- Every branch ends with `"\n"`, so there is exactly one line per test case.
- `long long` is used for safety against large values.

## 6. Test Evidence

Actual results below were produced by compiling `src/11172.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>3<br>10 20<br>20 10<br>10 10</code> | <code>&lt;<br>&gt;<br>=</code> | <code>&lt;<br>&gt;<br>=</code> ✅ | Sample input (old code: empty output at -O0) |
| Boundary case | <code>2<br>5 5<br>1 2</code> | <code>=<br>&lt;</code> | <code>=<br>&lt;</code> ✅ | Equal case not last (fails `uva11172.cpp`) |
| Edge case | <code>1<br>-1000000000 1000000000</code> | <code>&lt;</code> | <code>&lt;</code> ✅ | Negative and large values |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Same comparisons | Same comparisons |
| Edge Cases | Same | Same |
| Output Handling | Loop may run 0 times | Always t lines |
| Complexity | Same | Same |
| Code Quality | Uninitialized `i` | `int i = 0` |

### Reflection

- **Root cause:** I declared the loop counter without `= 0`, assuming it starts at 0.
- **Lesson learned:** Local variables in C++ are not zero-initialized; always write `int i = 0` in a for loop.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11172 / Relational Operators | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
