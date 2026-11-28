# Code Review Report: UVa 10071 - Back to High School Physics

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10071 (Regular)
- **Problem Title:** Back to High School Physics
- **Problem Link:** https://onlinejudge.org/external/100/10071.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/uva10071.cpp](./src/uva10071.cpp)
- **Source Code (Final/Accepted):** [src/10071.cpp](./src/10071.cpp)
- **Review Date:** 2026-11-28

## 2. Problem Statement in My Own Words

- Input: lines with velocity v and time t, until EOF.
- Output: the displacement after 2t seconds for a particle with constant acceleration.
- Core task: derive the formula and print 2 * v * t per line.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Simulate with physics formulas s = v0*t + a*t^2/2.
- Acceleration is unknown, which looked like a problem at first.
- Simulation is unnecessary: the answer is a closed formula.

### Final Strategy

- v is the velocity at time t, which is the average velocity over [0, 2t], so s = v * 2t.
- Edge cases: v negative (displacement negative), t = 0.

### Complexity Analysis

- **Time Complexity:** O(n)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read v, t
2.     PRINT 2 * v * t
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;

int main()
{   
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int v = 0;
    int t = 0;
    while (cin >> v >> t)
    {
        cout << 2 * v * t << "\n";
    }
    return 0;
}
```

**Why it failed:**

- No rejected version. Both copies (plus a midterm-review copy) contain the same accepted formula.

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
    int v = 0, t = 0, d = 0;
    while (cin >> v >> t) {
        d = v*2*t;
        cout << d << "\n";
    }
    return 0;
}
```

**Why it works:**

- Under constant acceleration, velocity at the midpoint of an interval equals the interval's average velocity.

## 6. Test Evidence

Actual results below were produced by compiling `src/10071.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>0 0<br>5 12</code> | <code>0<br>120</code> | <code>0<br>120</code> ✅ | Sample input |
| Boundary case | <code>100 200</code> | <code>40000</code> | <code>40000</code> ✅ | Upper bounds of v and t |
| Edge case | <code>-100 200</code> | <code>-40000</code> | <code>-40000</code> ✅ | Negative velocity |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Same | Same |
| Edge Cases | Same | Same |
| Input/Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | Fast I/O | Extra variable d |

### Reflection

- **Root cause:** Over-thinking the physics instead of looking for the closed formula.
- **Lesson learned:** Rewrite the problem as math first; many UVa easy problems are one formula.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10071 / Back to High School Physics | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
