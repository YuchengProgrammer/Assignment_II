# Code Review Report: UVa 11984 - A Change in Thermal Unit

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11984 (Bonus)
- **Problem Title:** A Change in Thermal Unit
- **Problem Link:** https://onlinejudge.org/external/119/11984.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/uva11984.cpp](./src/uva11984.cpp)
- **Review Date:** 2026-11-28

## 2. Problem Statement in My Own Words

- Input: T test cases, each with a Celsius temperature C and an increase D given in Fahrenheit.
- Output: `Case i: X` where X is the new Celsius temperature with 2 decimals.
- Core task: convert the Fahrenheit *difference* to Celsius and add it.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Convert C to F, add D, convert back.
- That works but adds the +32 offset twice and more rounding steps.
- A temperature difference does not need the +32 offset at all.

### Final Strategy

- New C = C + D * 5 / 9, printed with `fixed << setprecision(2)`.
- Use floating point (`5.0 / 9.0`) to avoid integer division.
- Edge cases: D = 0, negative C.

### Complexity Analysis

- **Time Complexity:** O(T)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ T
2. FOR i = 1..T
3.     READ C, D
4.     C = C + D * 5.0 / 9.0
5.     PRINT "Case i: " C with 2 decimals
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// No failing version: the first submission was accepted.
// See Correct Code below.
```

**Why it failed:**

- No rejected version; first submission was accepted.

### Correct Code

```cpp
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    double c;
    double d;
    for (int i = 0; i < t; i++)
    {
        cin >> c >> d;
        c += d * 5.0 / 9.0;
        cout << "Case " << (i + 1) << ": " << fixed << setprecision(2) << c << "\n";
    }
    return 0;
}
```

**Why it works:**

- A Fahrenheit difference converts to Celsius by the factor 5/9 only.
- `5.0 / 9.0` forces double arithmetic.

## 6. Test Evidence

Actual results below were produced by compiling `src/uva11984.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>2<br>100 0<br>0 100</code> | <code>Case 1: 100.00<br>Case 2: 55.56</code> | <code>Case 1: 100.00<br>Case 2: 55.56</code> ✅ | Sample input |
| Boundary case | <code>1<br>0 0</code> | <code>Case 1: 0.00</code> | <code>Case 1: 0.00</code> ✅ | Zero values |
| Edge case | <code>1<br>-10 9</code> | <code>Case 1: -5.00</code> | <code>Case 1: -5.00</code> ✅ | Negative Celsius |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Formula on difference |
| Edge Cases | - | - |
| Input/Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** Confusing a temperature value with a temperature difference.
- **Lesson learned:** Check whether a unit conversion applies to a value or a delta.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11984 / A Change in Thermal Unit | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
