# Code Review Report: UVa 11364 - Optimal Parking

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11364 (Regular)
- **Problem Title:** Optimal Parking
- **Problem Link:** https://onlinejudge.org/external/113/11364.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted (passes local tests)
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/11364.cpp](./src/11364.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: t test cases; each has n (1..20) and the positions of n stores on a straight street (0..99).
- Output: the shortest walk that visits every store and returns to the car, when the car may be parked anywhere.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Try every parking spot and simulate the walk.
- Better: wherever the car is (between the outermost stores), the walk must cover the street from the leftmost to the rightmost store and back.

### Final Strategy

- The answer is 2 * (max - min), whatever the parking spot.
- `max_element` / `min_element` find the two ends in one line each.
- Edge cases: one store (answer 0), all stores at the same position, stores given in any order.

### Complexity Analysis

- **Time Complexity:** O(n) per case
- **Space Complexity:** O(n)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ t
2. REPEAT t times
3.     READ n and stores
4.     PRINT 2 * (max(stores) - min(stores))
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// No failing version: the first submission was accepted.
// See Correct Code below.
```

**Why it failed:**

- No rejected version recorded.

### Correct Code

```cpp
#include<bits/stdc++.h>
using namespace std;

int main() {
    int t, n, walk;
    cin >> t;
    while(t--) {
        cin >> n;
        vector<int> stores(n);
        for(int i = 0; i < n; i++) {
            cin >> stores[i];
        }
        walk = 2*(*max_element(stores.begin(), stores.end())-*min_element(stores.begin(), stores.end()));
        cout << walk << '\n';
    }

    return 0;
}
```

**Why it works:**

- Any route that visits both outermost stores and returns must walk the segment [min, max] twice, and parking anywhere inside it achieves exactly that.

## 6. Test Evidence

Actual results below were produced by compiling `src/11364.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>2<br>4<br>24 13 89 37<br>6<br>7 30 41 14 39 42</code> | <code>152<br>70</code> | <code>152<br>70</code> ✅ | Sample input |
| Boundary case | <code>1<br>1<br>50</code> | <code>0</code> | <code>0</code> ✅ | Only one store |
| Edge case | <code>1<br>3<br>99 0 99</code> | <code>198</code> | <code>198</code> ✅ | Widest street, unsorted with repeats |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | 2 * (max - min) |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Look for a formula before simulating: here only the two outermost stores matter.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11364 / Optimal Parking | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
