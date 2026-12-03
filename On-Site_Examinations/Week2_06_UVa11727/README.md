# Code Review Report: UVa 11727 - Cost Cutting

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11727 (Regular)
- **Problem Title:** Cost Cutting
- **Problem Link:** https://onlinejudge.org/external/117/11727.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Accepted
- **Source Code (Initial/Fail):** [src/11727_initial.cpp](./src/11727_initial.cpp)
- **Source Code (Final/Accepted):** [src/uva11727.cpp](./src/uva11727.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T, then T lines with three distinct salaries.
- Output: `Case i: X` where X is the middle salary.
- Core task: find the median of three numbers.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class I used if/else to compare a, b, c and pick the middle one.
- Three numbers have 6 possible orders, but my conditions only covered 2 of them (a > b > c and c < a < b) and sent every other order to `c`.
- The loop counter was declared as `int i;` without `= 0`.

### Final Strategy

- Put the three values in a vector, `sort` it and print element [1].
- Sorting covers all 6 orders at once, so no case can be forgotten.
- Edge cases: already sorted, reverse sorted, median in the first position.

### Complexity Analysis

- **Time Complexity:** O(T) (sorting 3 elements is constant)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ T
2. FOR i = 1..T
3.     READ v[0], v[1], v[2]
4.     SORT v
5.     PRINT "Case i: " v[1]
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main() {
	int t;
	cin >> t;
	int a, b, c, ans;

	for (int i;i<t;i++) {
		cin >> a >> b >> c;
		if (a > b && b > c) {
			ans = b;
		}else if (a < b && b > c && a > c) {
			ans = a;
		}else {
			ans = c;
		}
		cout << "Case " << i+1 << ": " << ans << "\n";
	}
  	return 0;
}
```

**Why it failed:**

- The if/else only handles 2 of the 6 orders; the `else` always answers `c`, which is wrong whenever c is not the median.
- Sample case `1000 2000 3000` gives 3000 instead of 2000, and `1500 1200 1800` gives 1800 instead of 1500.
- `for (int i; i < t; i++)` uses an uninitialized `i` (undefined behavior): the loop may run the wrong number of times.

### Correct Code

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
	int t;
	cin >> t;
	vector<int> v(3);
	for (int i = 1; i<t+1; i++) {
		cin >> v[0] >> v[1] >> v[2];
		sort(v.begin(), v.end());
		cout << "Case " << i << ": " << v[1] << "\n";
	}
}
```

**Why it works:**

- After sorting, the middle index always holds the median, for every one of the 6 orders.
- The loop counter starts at 1, which also matches the `Case i:` numbering.

## 6. Test Evidence

Actual results below were produced by compiling `src/uva11727.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>3<br>1000 2000 3000<br>3000 2500 1500<br>1500 1200 1800</code> | <code>Case 1: 2000<br>Case 2: 2500<br>Case 3: 1500</code> | <code>Case 1: 2000<br>Case 2: 2500<br>Case 3: 1500</code> ✅ | Sample input (fails old code) |
| Boundary case | <code>1<br>10000 1000 9999</code> | <code>Case 1: 9999</code> | <code>Case 1: 9999</code> ✅ | Max salary range |
| Edge case | <code>1<br>1 2 3</code> | <code>Case 1: 2</code> | <code>Case 1: 2</code> ✅ | Sorted order goes to wrong else branch |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`11727_initial.cpp`) gave <code>Case 1: 3000<br>Case 2: 2500<br>Case 3: 1800</code> instead of the expected output.
- Edge case: the initial version (`11727_initial.cpp`) gave <code>Case 1: 3</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | if/else covers 2 of 6 orders | `sort` covers all orders |
| Edge Cases | Median not in b or a -> wrong | Every order correct |
| Output Handling | Same output format | Same output format |
| Complexity | Same | Same |
| Code Quality | Uninitialized `i` | Counter starts at 1 |

### Reflection

- **Root cause:** I tried to list the orderings by hand and missed most of them.
- **Lesson learned:** When a problem needs the middle value, sort first instead of writing comparisons by hand.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11727 / Cost Cutting | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
