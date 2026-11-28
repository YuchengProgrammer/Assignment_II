# Code Review Report: UVa 10055 - Hashmat the Brave Warrior

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10055 (Regular)
- **Problem Title:** Hashmat the Brave Warrior
- **Problem Link:** https://onlinejudge.org/external/100/10055.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/uva10055.cpp](./src/uva10055.cpp)
- **Source Code (Final/Accepted):** [src/10055.cpp](./src/10055.cpp)
- **Review Date:** 2026-11-28

## 2. Problem Statement in My Own Words

- Input: many lines, each with two non-negative integers (army sizes), until EOF.
- Output: the absolute difference of the two numbers, one per line.
- Constraint: values can reach 2^32, which overflows a 32-bit `int`.
- Core task: read pairs until EOF and print |a - b|.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Read two `int`s and print `a - b`.
- Risk: the order of the two numbers is not guaranteed, and values exceed `int` range.
- Using `int` overflows for inputs near 2^32, and `a - b` can be negative.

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
#include <cmath>
using namespace std;

int main()
{   
    ios_base::sync_with_stdio(false); //預設情況下，C++ 會將自己的串流(cin/cout)與 C 的串流(scanf/printf)進行同步，以便混用。關閉這個同步可以移除沈重的相容性開銷。
    cin.tie(NULL); //加速輸入/輸出
    long long a; // input <= 2^32，超過int(2^31)最大能夠裝載的極限(21 億)，如果硬塞進 int 裡面，會發生整數溢位(Integer Overflow)，所以用long long(9*10^18)儲存。
    long long b;
    while (cin >> a >> b)
    {   
        cout << abs(a-b) << "\n";
    }
    return 0;
}
```

**Why it failed:**

- No rejected version. The first version used `abs()` from `<cmath>` with fast I/O; the final rewrite uses an explicit if/else so it does not depend on which `abs` overload is picked.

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

- Both operands are 64-bit, so the difference is exact for all inputs up to 2^32.
- Subtracting the smaller from the larger always gives a non-negative result.

## 6. Test Evidence

Actual results below were produced by compiling `src/10055.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>10 12<br>10 14<br>100 200</code> | <code>2<br>4<br>100</code> | <code>2<br>4<br>100</code> ✅ | Sample input |
| Boundary case | <code>4294967296 0</code> | <code>4294967296</code> | <code>4294967296</code> ✅ | Value at 2^32 needs 64-bit |
| Edge case | <code>5 5</code> | <code>0</code> | <code>0</code> ✅ | Equal values |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Uses `abs()` | Explicit if/else |
| Edge Cases | Same | Same |
| Input/Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | Fast I/O + comments | Simpler, no `<cmath>` |

### Reflection

- **Root cause:** Knowing the input range up front is what decides the data type.
- **Lesson learned:** Check the maximum input value before choosing `int`.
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
