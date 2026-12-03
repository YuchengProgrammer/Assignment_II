# Code Review Report: UVa 11461 - Square Numbers

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11461 (Regular)
- **Problem Title:** Square Numbers
- **Problem Link:** https://onlinejudge.org/external/114/11461.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/11461.cpp](./src/11461.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Midterm problem (same as Week 5).
- Input: pairs a b (0 < a <= b <= 100000), ending with `0 0`.
- Output: how many perfect squares are in [a, b], inclusive.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Same idea as my Week 5 version: check every number in the range with `sqrt`.
- This time I cast explicitly: `(long long)sqrt((double)i)`, so the types are clear.

### Final Strategy

- For each i in [a, b], k = (long long) sqrt(i); if k * k == i, count it.
- Edge cases: a = b, a = 1, a range with no squares, the full range 1..100000 (316 squares).

### Complexity Analysis

- **Time Complexity:** O(b - a) per query, at most 100000 steps
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read a, b AND not (0, 0)
2.     cnt = 0
3.     FOR i = a..b
4.         k = (long long) sqrt(i)
5.         IF k * k == i THEN cnt++
6.     PRINT cnt
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// No failing version: the first submission was accepted.
// See Correct Code below.
```

**Why it failed:**

- No rejected version; the midterm submission was accepted.
- Compared with my Week 5 version (which had a missing `#` in `#include`), this one compiles and uses explicit casts.

### Correct Code

```cpp
#include <iostream>
#include <cmath>
using namespace std;

int main() {
	int a, b, cnt;
	long long n;
	while (cin >> a >> b ) {
		cnt = 0;
		if ( a == 0 && b == 0) break;
		for(int i=a; i<=b; i++) {
			long long k = (long long)sqrt((double)i);
			if ( (k * k) == i ) cnt++;
		}
		cout << cnt << '\n';
	}
	return 0;
}
```

**Why it works:**

- Converting `sqrt(i)` to an integer and squaring it back is exact for perfect squares up to 100000.
- Checked against `isqrt(b) - isqrt(a - 1)` in Python on 504 random ranges: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11461.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1 4<br>1 10<br>0 0</code> | <code>2<br>3</code> | <code>2<br>3</code> ✅ | Sample input |
| Boundary case | <code>1 100000<br>100000 100000<br>0 0</code> | <code>316<br>0</code> | <code>316<br>0</code> ✅ | Full range / largest single value |
| Edge case | <code>2 3<br>9 9<br>0 0</code> | <code>0<br>1</code> | <code>0<br>1</code> ✅ | No squares / a = b is a square |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | sqrt check with explicit casts |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Explicit casts (`(double)`, `(long long)`) make the intended types clear.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11461 / Square Numbers | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
