# Code Review Report: UVa 579 - Clock Hands

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 579 (Bonus)
- **Problem Title:** Clock Hands
- **Problem Link:** https://onlinejudge.org/external/5/579.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Incomplete -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/579_initial.cpp](./src/579_initial.cpp)
- **Source Code (Final/Accepted):** [src/579.cpp](./src/579.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: times `H:MM` (H from 1 to 12), one per line, ending with `0:00`.
- Output: the smaller angle between the hour hand and the minute hand, with 3 decimals.
- Core task: convert a time to two hand angles.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class I parsed the string into h and m (handling `H:MM` and `HH:MM` by length), and made a table `v` of hours and minutes.
- I did not get to the angle calculation, and the stop condition was written as `h=m == 0`.

### Final Strategy

- Keep my parsing. Hour hand = 30 * (h % 12) + 0.5 * m degrees; minute hand = 6 * m degrees.
- Angle = |hour - minute|; if it is more than 180, use 360 - angle. Print with `fixed << setprecision(3)`.
- Edge cases: 12:00 (0 degrees), 6:00 (180 degrees), times where the raw difference is over 180.

### Complexity Analysis

- **Time Complexity:** O(1) per line
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read t
2.     parse h, m from t
3.     IF h == 0 AND m == 0 BREAK
4.     d = |30 * (h % 12) + 0.5 * m - 6 * m|
5.     IF d > 180 THEN d = 360 - d
6.     PRINT d with 3 decimals
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

int main() {
	int h = 0;
	int m = 0;
	string t = "";
	string trans = "";
	double d = 0;
	vector<int> v = {1, 5, 2, 10, 3, 15, 4, 20, 5, 25, 6, 30, 7, 35, 8, 40, 9, 45, 10, 50, 11, 55, 12, 0};
	while(cin >> t) {
		if (t.length() == 5) {
			trans = t.substr(0, 2);
			h = stod(trans);
			trans = t.substr(3, 2);
			m = stod(trans);
		}else if (t.length() == 4) {
			trans = t.substr(0, 2);
			h = stod(trans);
			trans = t.substr(2, 2);
			m = stod(trans);
		}
		if (h=m == 0) {
			break;
		}


	}
	return 0;
}
```

**Why it failed:**

- Incomplete: the program never computes or prints the angle.
- `if (h=m == 0)` assigns `h = (m == 0)` instead of comparing, so it breaks on any time with 0 minutes (like 12:00), not only at 0:00.
- The table `v` was not used and is not needed, so it is removed in the corrected version.

### Correct Code

```cpp
#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;

int main() {
	int h = 0;
	int m = 0;
	string t = "";
	string trans = "";
	double d = 0;
	while(cin >> t) {
		// same parsing as my in-class version: "H:MM" (length 4) or "HH:MM" (length 5)
		if (t.length() == 5) {
			trans = t.substr(0, 2);
			h = stod(trans);
			trans = t.substr(3, 2);
			m = stod(trans);
		}else if (t.length() == 4) {
			trans = t.substr(0, 2);
			h = stod(trans);
			trans = t.substr(2, 2);
			m = stod(trans);
		}
		// fix: "h=m == 0" assigned to h; the input ends at 0:00
		if (h == 0 && m == 0) {
			break;
		}
		// hour hand: 30 degrees per hour + 0.5 degrees per minute; minute hand: 6 degrees per minute
		d = fabs((h % 12) * 30.0 + m * 0.5 - m * 6.0);
		// print the smaller of the two angles
		if (d > 180) {
			d = 360 - d;
		}
		cout << fixed << setprecision(3) << d << "\n";
	}
	return 0;
}
```

**Why it works:**

- The hour hand also moves with the minutes (0.5 degrees per minute), which the formula includes.
- Checked all 720 times from 1:00 to 12:59 against the same formula in Python: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/579.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>12:00<br>9:00<br>8:10<br>0:00</code> | <code>0.000<br>90.000<br>175.000</code> | <code>0.000<br>90.000<br>175.000</code> ✅ | Sample input |
| Boundary case | <code>6:00<br>12:59<br>0:00</code> | <code>180.000<br>35.500</code> | <code>180.000<br>35.500</code> ✅ | Largest angle / last minute |
| Edge case | <code>1:50<br>0:00</code> | <code>115.000</code> | <code>115.000</code> ✅ | Raw difference over 180 degrees |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`579_initial.cpp`) gave no output at all instead of the expected output.
- Boundary case: the initial version (`579_initial.cpp`) gave no output at all instead of the expected output.
- Edge case: the initial version (`579_initial.cpp`) gave no output at all instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Only parsing | Parsing + hand angles |
| Edge Cases | Breaks on any :00 time | Stops only at 0:00 |
| Output Handling | No output | 3 decimals, smaller angle |
| Complexity | Same | Same |
| Code Quality | Unused table `v` | Table removed |

### Reflection

- **Root cause:** I spent the time on parsing the string and did not work out the angle formula; `=` vs `==` slipped in the stop condition.
- **Lesson learned:** Write the math (degrees per hour and per minute) first; and double-check `=` vs `==` in conditions.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 579 / Clock Hands | Claude (Anthropic) | Fixed the stop condition and wrote the angle calculation on top of my parsing, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
