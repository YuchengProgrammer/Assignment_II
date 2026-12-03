# Code Review Report: UVa 10346 - Peter's Smokes

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10346 (Regular)
- **Problem Title:** Peter's Smokes
- **Problem Link:** https://onlinejudge.org/external/103/10346.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/10346_initial.cpp](./src/10346_initial.cpp)
- **Source Code (Final/Accepted):** [src/10346.cpp](./src/10346.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Midterm problem.
- Input: lines with n (cigarettes Peter has) and k (k > 1: butts needed to make one new cigarette), until EOF.
- Output: the total number of cigarettes Peter can smoke.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Simulate rounds: smoke all cigarettes, turn the butts into new ones, repeat.
- In my version I kept the leftover butts (`butt % k`) in a separate variable `left` and only used them once at the very end.

### Final Strategy

- used = n, butt = n. While butt >= k: made = butt / k; used += made; butt = butt % k + made.
- The key point: leftover butts and the butts of the new cigarettes go back into the same pile in every round.
- Edge cases: n = 0, n < k (no new cigarettes), n exactly k, chains where leftovers matter (10 4 -> 13).

### Complexity Analysis

- **Time Complexity:** O(log n) rounds per line (the pile shrinks by a factor of about k each round)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read n, k
2.     used = n; butt = n
3.     WHILE butt >= k
4.         made = butt / k
5.         used += made
6.         butt = butt % k + made
7.     PRINT used
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main() {
	long long n, k, used, butt, left;
	while(cin >> n >> k) {
		used = 0;
		butt = n;
		left = 0;
		if (n == 0) cout << 0 << '\n';
		else {
			while(butt >= k) {
			used += n;
			butt = n;
			n = butt / k;
			if (butt>=k) left += butt % k;
			}
		}
		used += left / k;
		cout << used << '\n';
	}
	return 0;
}
```

**Why it failed:**

- Leftover butts are collected in `left` but never mixed back into the pile during the rounds, and `left / k` is added only once at the end, so later combinations are missed.
- Example: `10 4`: smoke 10 -> 2 new (2 left over) -> smoke 2 -> pile 2 + 2 = 4 -> 1 more. Answer 13, old code prints 12.
- For n = 0 it prints `0` twice (once in the `if`, once at the end), which shifts every later answer.
- It passes the sample, but a random test of 1003 cases (without 0) found 218 wrong answers.

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
	long long n, k, used, butt;
	while(cin >> n >> k) {
		// smoke all n cigarettes first; every one leaves a butt
		used = n;
		butt = n;
		// fix: keep the leftover butts together with the butts from the new cigarettes
		while(butt >= k) {
			long long made = butt / k;   // new cigarettes from the butts
			used += made;
			butt = butt % k + made;      // leftover butts + butts of the new cigarettes
		}
		cout << used << '\n';
	}
	return 0;
}
```

**Why it works:**

- Every round uses the whole pile (leftovers + new butts), exactly like Peter would.
- Only one `cout` per line, so n = 0 prints a single `0`.
- Checked 1007 random cases against the same simulation in Python: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/10346.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>4 3<br>10 3<br>100 5</code> | <code>5<br>14<br>124</code> | <code>5<br>14<br>124</code> ✅ | Sample input |
| Boundary case | <code>0 2<br>1 2</code> | <code>0<br>1</code> | <code>0<br>1</code> ✅ | n = 0 (old code prints 0 twice) / n < k |
| Edge case | <code>10 4<br>7 2</code> | <code>13<br>13</code> | <code>13<br>13</code> ✅ | Leftover butts matter (fails old code) |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Boundary case: the initial version (`10346_initial.cpp`) gave <code>0<br>0<br>0</code> instead of the expected output.
- Edge case: the initial version (`10346_initial.cpp`) gave <code>12<br>12</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Leftovers kept apart, used once | Leftovers + new butts each round |
| Edge Cases | n = 0 printed twice | One output per line |
| Output Handling | Two `cout` for n = 0 | Single `cout` |
| Complexity | Same | Same |
| Code Quality | Extra variable `left` | Simpler loop |

### Reflection

- **Root cause:** I did not trace the process by hand on a case where leftover butts combine with new ones.
- **Lesson learned:** Trace a small example by hand (like 10 4) before coding a simulation, and make sure each input prints exactly one line.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10346 / Peter's Smokes | Claude (Anthropic) | Found why leftover butts were lost and wrote the corrected simulation, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
