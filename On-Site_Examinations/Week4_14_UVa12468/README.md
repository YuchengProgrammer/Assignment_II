# Code Review Report: UVa 12468 - Zapping

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12468 (Regular)
- **Problem Title:** Zapping
- **Problem Link:** https://onlinejudge.org/external/124/12468.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/12468_initial.cpp](./src/12468_initial.cpp)
- **Source Code (Final/Accepted):** [src/12468.cpp](./src/12468.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: pairs `a b` (current channel and target channel, 0 to 99), ending with `-1 -1`.
- Output: the minimum number of button presses (up or down; 99 wraps to 0 and 0 to 99).
- Core task: the shorter way around a circle of 100 channels.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Compute both directions: going up (l) and going down (r), with the wrap-around, then print the smaller one.
- Risk: off-by-one in the wrap-around formulas.

### Final Strategy

- If b > a: up = b - a, down = (99 - b) + (a + 1); if b < a: the mirror image. Print min(up, down).
- Fix: if a == b, both are 0.
- Equivalent formula used for testing: min(|a - b|, 100 - |a - b|).
- Edge cases: same channel, 0 and 99 (one press), opposite channels (50 apart).

### Complexity Analysis

- **Time Complexity:** O(1) per pair
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read a, b AND not (-1, -1)
2.     IF b > a THEN l = b - a; r = (99 - b) + (a + 1)
3.     ELSE IF b < a THEN l = (99 - a) + (b + 1); r = a - b
4.     ELSE l = 0; r = 0
5.     PRINT min(l, r)
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main() {
	int a = 0; // current channel
	int b = 0; // target channel
	int l = 0;
	int r = 0;

	while(cin >> a >> b) {
		if (a == -1 && b == -1) {
			break;
		}
		if (b>a) {
			l = b-a;
			r = (99-b) + (a-0+1);
		}else if (b<a) {
			l = (99-a) + (b-0+1);
			r = a-b;
		}else {

		}
		if (l>=r) {
			cout << r << "\n";
		}else {
			cout << l << "\n";
		}
	}
    return 0;
}
```

**Why it failed:**

- The `else` branch for a == b is empty, so `l` and `r` keep the values from the previous pair.
- Example: `3 9` then `5 5` prints 6 and 6; the second answer should be 0.
- A random test of 3003 cases found 35 mismatches, all with a == b.

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
	int a = 0; // current channel
	int b = 0; // target channel
	int l = 0;
	int r = 0;

	while(cin >> a >> b) {
		if (a == -1 && b == -1) {
			break;
		}
		if (b>a) {
			l = b-a;
			r = (99-b) + (a-0+1);
		}else if (b<a) {
			l = (99-a) + (b-0+1);
			r = a-b;
		}else {
			// fix: same channel needs 0 presses (before, l and r kept the previous case's values)
			l = 0;
			r = 0;
		}
		if (l>=r) {
			cout << r << "\n";
		}else {
			cout << l << "\n";
		}
	}
    return 0;
}
```

**Why it works:**

- Both wrap-around formulas were already correct; setting l = r = 0 for a == b removes the leftover values.
- Checked against min(|a - b|, 100 - |a - b|) on 3003 random cases: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/12468.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>3 9<br>0 99<br>18 59<br>-1 -1</code> | <code>6<br>1<br>41</code> | <code>6<br>1<br>41</code> ✅ | Sample-style input with wrap-around |
| Boundary case | <code>0 50<br>99 0<br>-1 -1</code> | <code>50<br>1</code> | <code>50<br>1</code> ✅ | Opposite channels / wrap 99 to 0 |
| Edge case | <code>3 9<br>5 5<br>-1 -1</code> | <code>6<br>0</code> | <code>6<br>0</code> ✅ | Same channel after another case (fails old code) |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Edge case: the initial version (`12468_initial.cpp`) gave <code>6<br>6</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Empty branch for a == b | `l = r = 0` |
| Edge Cases | Old values reused | Same channel gives 0 |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | Empty else | Every branch assigns |

### Reflection

- **Root cause:** I left the `else` branch empty, thinking nothing needs to happen when the channels are the same.
- **Lesson learned:** An empty branch is a warning sign: variables declared outside the loop still hold old values.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 12468 / Zapping | Claude (Anthropic) | Found the same-channel bug and added the fix (`l = r = 0`), and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
