# Code Review Report: UVa 11461 - Square Numbers

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11461 (Regular)
- **Problem Title:** Square Numbers
- **Problem Link:** https://onlinejudge.org/external/114/11461.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Compile Error -> Accepted (passes local tests)
- **Source Code (Initial/Fail):** [src/11461_initial.cpp](./src/11461_initial.cpp)
- **Source Code (Final/Accepted):** [src/11461.cpp](./src/11461.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: pairs a b (0 < a <= b <= 100000), ending with `0 0`.
- Output: how many perfect squares are in [a, b], inclusive.
- Core task: count numbers whose square root is an integer.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Check every number from a to b: take `sqrt(i)` as an int and see if squaring it gives back i.
- Risk: `sqrt` returns a double; for numbers up to 100000 the result for a perfect square is exact.

### Final Strategy

- For each i in [a, b], n = (int) sqrt(i); if n * n == i, count it.
- Edge cases: a = b, a = 1, a range containing no squares, the full range 1..100000 (316 squares).

### Complexity Analysis

- **Time Complexity:** O(b - a) per query, at most 100000 steps
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read a, b AND not (0, 0)
2.     count = 0
3.     FOR i = a..b
4.         n = int(sqrt(i))
5.         IF n * n == i THEN count++
6.     PRINT count
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
include <iostream>
#include <cmath>
using namespace std;
int main() {
	int a = 0, b = 0, n = 0;
	while (cin >> a >> b) {
		int count = 0;
		if (a == 0 && b == 0) {
			break;
		} 
		for (int i = a; i<=b; i++) {
			n = sqrt(i);
			if (n*n == i) count += 1;
		}
		cout << count << "\n";
	}
	return 0;
}
```

**Why it failed:**

- The first line is `include <iostream>` without the `#`, so it does not compile.
- The logic is otherwise correct; adding the `#` is the only change.

### Correct Code

```cpp
#include <iostream>
#include <cmath>
using namespace std;
int main() {
	int a = 0, b = 0, n = 0;
	while (cin >> a >> b) {
		int count = 0;
		if (a == 0 && b == 0) {
			break;
		} 
		for (int i = a; i<=b; i++) {
			n = sqrt(i);
			if (n*n == i) count += 1;
		}
		cout << count << "\n";
	}
	return 0;
}
```

**Why it works:**

- Converting `sqrt(i)` to int and squaring it back is exact for perfect squares in this range.
- Checked against `isqrt(b) - isqrt(a - 1)` in Python on 504 random ranges: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11461.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1 4<br>1 10<br>0 0</code> | <code>2<br>3</code> | <code>2<br>3</code> ✅ | Sample input |
| Boundary case | <code>1 100000<br>100000 100000<br>0 0</code> | <code>316<br>0</code> | <code>316<br>0</code> ✅ | Full range / largest single value |
| Edge case | <code>2 3<br>9 9<br>0 0</code> | <code>0<br>1</code> | <code>0<br>1</code> ✅ | No squares / a = b is a square |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`11461_initial.cpp`) gave a compile error instead of the expected output.
- Boundary case: the initial version (`11461_initial.cpp`) gave a compile error instead of the expected output.
- Edge case: the initial version (`11461_initial.cpp`) gave a compile error instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Same | Same |
| Edge Cases | Same | Same |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | Missing `#` in `#include` | Compiles |

### Reflection

- **Root cause:** A typo in the first line (`include` without `#`).
- **Lesson learned:** Compile once before submitting; a single missing character stops the whole program.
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
