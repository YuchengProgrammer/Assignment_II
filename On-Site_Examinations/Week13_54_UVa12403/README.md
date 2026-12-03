# Code Review Report: UVa 12403 - Save Setu

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12403 (Regular)
- **Problem Title:** Save Setu
- **Problem Link:** https://onlinejudge.org/external/124/12403.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted (passes local tests)
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/12403.cpp](./src/12403.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T operations (T <= 100); each is `donate K` (100 <= K <= 10^5) or `report`.
- Output: for each `report`, the total amount donated so far.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Keep a running total; add on `donate`, print on `report`.

### Final Strategy

- Read the command word; only `donate` is followed by a number.
- The largest total is 100 * 10^5 = 10^7, which fits in `int`.
- Edge cases: `report` before any donation (prints 0), several reports in a row.

### Complexity Analysis

- **Time Complexity:** O(T)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. sum = 0
2. REPEAT T times
3.     READ s
4.     IF s == "donate" THEN READ k; sum += k
5.     ELSE IF s == "report" THEN PRINT sum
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
	int t, sum = 0, n;
	string s;
	cin >> t;
	for(int i = 0; i < t; i++) {
		cin >> s;
		if(s == "donate") {
			cin >> n;
			sum += n;
		}else if(s == "report") {
			cout << sum << '\n';
		}
	}
	return 0;
}
```

**Why it works:**

- The total is updated before any later report, so each report prints all donations so far.

## 6. Test Evidence

Actual results below were produced by compiling `src/12403.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>4<br>donate 1000<br>report<br>donate 500<br>report</code> | <code>1000<br>1500</code> | <code>1000<br>1500</code> ✅ | Sample input |
| Boundary case | <code>1<br>report</code> | <code>0</code> | <code>0</code> ✅ | Report before any donation |
| Edge case | <code>4<br>donate 100000<br>donate 100000<br>report<br>report</code> | <code>200000<br>200000</code> | <code>200000<br>200000</code> ✅ | Largest donations, two reports in a row |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Running total |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Read the command first, then read extra values only for commands that have them.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 12403 / Save Setu | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
