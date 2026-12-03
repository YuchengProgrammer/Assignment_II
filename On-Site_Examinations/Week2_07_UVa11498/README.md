# Code Review Report: UVa 11498 - Division of Nlogonia

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11498 (Bonus)
- **Problem Title:** Division of Nlogonia
- **Problem Link:** https://onlinejudge.org/external/114/11498.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/uva11498.cpp](./src/uva11498.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: several test blocks. Each starts with K (0 ends input), then the division point N M, then K residence coordinates.
- Output: `divisa` if the point lies on a border line, otherwise NO / NE / SO / SE.
- Core task: classify each point into a quadrant relative to (N, M).

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Check quadrants first, then borders.
- Risk: points on the border would be wrongly classified into a quadrant.

### Final Strategy

- Check the border (x == N or y == M) first, then split on x then y.
- Edge case: K = 0 terminates the input.

### Complexity Analysis

- **Time Complexity:** O(total K)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read K (stop when read of N M fails after K = 0)
2.     READ N, M
3.     REPEAT K times
4.         READ x, y
5.         IF x == N OR y == M PRINT divisa
6.         ELSE IF x < N: PRINT (y > M ? NO : SO)
7.         ELSE PRINT (y > M ? NE : SE)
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
using namespace std;
int main() {
	int k, n, m, x, y;
	while (cin >> k) {
		cin >> n >> m;
		for (int i = 0; i<k; i++) {
			cin >> x >> y;
			if (x == n || y == m) {
				cout << "divisa" << "\n";
			}else if (x<n) {
				if (y>m) {
					cout << "NO" << "\n";
				}else {
					cout << "SO" << "\n";
				}
			}else {
				if (y>m) {
					cout << "NE" << "\n";
				}else {
					cout << "SE" << "\n";
				}
			}
		}
	}
	return 0;
}
```

**Why it works:**

- Border check first removes the ambiguous points before quadrant logic runs.

## 6. Test Evidence

Actual results below were produced by compiling `src/uva11498.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>3<br>2 1<br>10 10<br>-10 1<br>0 33<br>0</code> | <code>NE<br>divisa<br>NO</code> | <code>NE<br>divisa<br>NO</code> ✅ | Sample input part 1 |
| Boundary case | <code>1<br>0 0<br>0 5<br>0</code> | <code>divisa</code> | <code>divisa</code> ✅ | Point on vertical border |
| Edge case | <code>2<br>0 0<br>-1 -1<br>1 -1<br>0</code> | <code>SO<br>SE</code> | <code>SO<br>SE</code> ✅ | Southern quadrants |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Border first |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Handle the degenerate case (on the line) before the general case.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11498 / Division of Nlogonia | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
