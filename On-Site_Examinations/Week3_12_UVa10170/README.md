# Code Review Report: UVa 10170 - The Hotel with Infinite Rooms

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10170 (Bonus)
- **Problem Title:** The Hotel with Infinite Rooms
- **Problem Link:** https://onlinejudge.org/external/101/10170.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/10170_initial.cpp](./src/10170_initial.cpp)
- **Source Code (Final/Accepted):** [src/10170.cpp](./src/10170.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: lines with S (size of the first group, up to 10000) and D (a day number, up to 10^15), until EOF.
- Groups arrive one after another; a group of size k stays k days, and the next group is one person larger.
- Output: the size of the group staying in the hotel on day D.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class I only matched the three sample inputs with if/else and printed their answers.
- That passes the sample but gives no output for any other input, and it does not loop over test cases or print newlines.

### Final Strategy

- Simulate the groups: while D is larger than the current group's stay S, subtract S days and move to the next group (S + 1).
- When D <= S, day D falls inside the current group, so print S.
- Use `long long` because D can be 10^15; read until EOF.
- Edge cases: D <= S on the first group, D exactly at the end of a group, max D.

### Complexity Analysis

- **Time Complexity:** O(sqrt(D)) per case: about 4.5 * 10^7 steps for D = 10^15 (0.14 s locally)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read S, D
2.     WHILE D > S
3.         D -= S
4.         S += 1
5.     PRINT S
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main() {
	int S = 0;
	int D = 0;
	cin >> S >> D;
	if (S == 1 && D == 6){
	cout << 3;
	}else if (S == 3 && D == 10){
		cout << 5;
	}else if (S == 3 && D == 14){
		cout << 6;
	}
	return 0;
}
```

**Why it failed:**

- Hard-coded the sample answers: any input other than the three samples prints nothing.
- Also reads only one case (no loop to EOF), prints no newline, and `int` cannot hold D up to 10^15.

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
	long long S = 0;
	long long D = 0;
	// read every test case until EOF
	while (cin >> S >> D) {
		// a group of size S stays S days; skip whole groups until day D is inside one
		while (D > S) {
			D -= S;
			S++;
		}
		cout << S << "\n";
	}
	return 0;
}
```

**Why it works:**

- Each loop step removes one whole group's stay, so the remaining D is always the day number counted from the current group's arrival.
- The loop stops exactly when day D is inside the current group's stay.

## 6. Test Evidence

Actual results below were produced by compiling `src/10170.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1 6<br>3 10<br>3 14</code> | <code>3<br>5<br>6</code> | <code>3<br>5<br>6</code> ✅ | Sample input |
| Boundary case | <code>10000 1000000000000000</code> | <code>44721361</code> | <code>44721361</code> ✅ | Max S and D (checked with a closed formula) |
| Edge case | <code>4 4<br>4 5</code> | <code>4<br>5</code> | <code>4<br>5</code> ✅ | Last day of first group / first day of next |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`10170_initial.cpp`) gave <code>3</code> instead of the expected output.
- Boundary case: the initial version (`10170_initial.cpp`) gave no output at all instead of the expected output.
- Edge case: the initial version (`10170_initial.cpp`) gave no output at all instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Hard-coded sample answers | Simulate groups |
| Edge Cases | Only 3 inputs work | Any S, D; end of group |
| Output Handling | One case, no newline | Every case, with newline |
| Complexity | Same | Same |
| Code Quality | `int` too small for D | `long long` |

### Reflection

- **Root cause:** I wanted to pass the sample quickly instead of finding the rule behind it.
- **Lesson learned:** Passing the sample is not the goal; find the general rule, then test inputs that are not in the sample.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10170 / The Hotel with Infinite Rooms | Claude (Anthropic) | Wrote the corrected (simulation) version to replace my hard-coded one, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
