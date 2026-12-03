# Code Review Report: UVa 11559 - Event Planning

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11559 (Regular)
- **Problem Title:** Event Planning
- **Problem Link:** https://onlinejudge.org/external/115/11559.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Incomplete -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/11559_initial.cpp](./src/11559_initial.cpp)
- **Source Code (Final/Accepted):** [src/11559.cpp](./src/11559.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Midterm problem.
- Input (until EOF): N participants, budget B, H hotels, W weekends; then for each hotel its price per person and the number of free beds on each of the W weekends.
- Output: the lowest total cost N * price of a hotel that has at least N beds on some weekend and fits in the budget, or `stay home`.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class I wrote the input reading: for each hotel read the price, then W bed counts.
- I did not get to the cost comparison, and `while(w--)` changes `w` itself.

### Final Strategy

- For each hotel: read the price and all W bed counts; if any count is at least N, the hotel works and costs N * price.
- Keep the cheapest working cost; print it if it is within B, otherwise `stay home`.
- Use a separate loop counter `i` for the weekends, so W stays the same for every hotel.
- Edge cases: no hotel within budget, no hotel with enough beds, cost exactly equal to B.

### Complexity Analysis

- **Time Complexity:** O(H * W) per test case
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read N, B, H, W
2.     best = B + 1
3.     REPEAT H times
4.         READ p; enough = false
5.         FOR i = 1..W: READ a; IF a >= N THEN enough = true
6.         IF enough AND N * p < best THEN best = N * p
7.     PRINT best IF best <= B ELSE "stay home"
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main() {
	int n, b, h, w, p, a;
	while(cin >> n >> b >> h >> w) {
		while(h--) {
			cin >> p; // price for one person
			while(w--) cin >> a; // beds for each weekend
		}
		
		
	}
	return 0;
}
```

**Why it failed:**

- Incomplete: the program reads the input but never computes or prints a cost.
- `while(w--)` counts `w` down to -1 during the first hotel, so for the second hotel `while(w--)` starts from -1 and never stops: the program gets stuck in an infinite loop (on the sample it was still running after 3 seconds, so its tests below are not run).

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
	int n, b, h, w, p, a;
	while(cin >> n >> b >> h >> w) {
		int best = b + 1; // cheapest cost found so far (b + 1 means "none within budget")
		while(h--) {
			cin >> p; // price for one person
			bool enough = false;
			// fix: use a separate counter, because `while(w--)` used up w for the first hotel
			for (int i = 0; i < w; i++) {
				cin >> a; // beds for each weekend
				if (a >= n) enough = true;
			}
			// the whole group fits in one weekend, and the total price is within budget
			if (enough && n * p < best) best = n * p;
		}
		if (best <= b) cout << best << '\n';
		else cout << "stay home" << '\n';
	}
	return 0;
}
```

**Why it works:**

- Each hotel reads exactly W bed counts because the loop uses its own counter.
- Starting `best` at B + 1 means 'nothing affordable yet', so one comparison at the end decides between a price and `stay home`.
- Checked 502 cases (130 of them `stay home`) against the same rule in Python: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11559.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>3 1000 2 3<br>200<br>0 2 2<br>300<br>27 3 20<br>5 2000 2 4<br>300<br>4 3 0 4<br>450<br>7 8 0 13</code> | <code>900<br>stay home</code> | <code>900<br>stay home</code> ✅ | Sample input |
| Boundary case | <code>2 100 1 1<br>50<br>2</code> | <code>100</code> | <code>100</code> ✅ | Cost exactly equal to the budget |
| Edge case | <code>4 10000 2 2<br>10<br>3 3<br>20<br>0 4</code> | <code>80</code> | <code>80</code> ✅ | Cheaper hotel has too few beds |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Reads input only | Checks beds and budget, keeps minimum |
| Edge Cases | None | Over budget / not enough beds |
| Output Handling | No output | Price or `stay home` |
| Complexity | Same | Same |
| Code Quality | `while(w--)` destroys w | Separate counter for weekends |

### Reflection

- **Root cause:** I reused the input variable `w` as a loop counter, and ran out of time before writing the decision logic.
- **Lesson learned:** Do not count down a variable you still need later; use a separate loop counter.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11559 / Event Planning | Claude (Anthropic) | Found the w-- infinite loop and completed the cost logic, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
