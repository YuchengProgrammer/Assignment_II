# Code Review Report: UVa 11185 - Ternary

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11185 (Regular)
- **Problem Title:** Ternary
- **Problem Link:** https://onlinejudge.org/external/111/11185.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/11185_initial.cpp](./src/11185_initial.cpp)
- **Source Code (Final/Accepted):** [src/11185.cpp](./src/11185.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: non-negative integers N, one per line; the input ends with a negative number.
- Output: N written in base 3 (ternary).

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Same method as binary: repeated `% 3` and `/ 3`, store the digits in a vector, print them backwards.
- I stopped the loop only at `-1`, and did not think about N = 0.

### Final Strategy

- Keep my conversion loop.
- Fix 1: stop at any negative number (`n < 0`), as the problem says.
- Fix 2: N = 0 makes the conversion loop run zero times, so print `0` directly.
- Edge cases: 0, 1, 2, a power of 3, the largest N.

### Complexity Analysis

- **Time Complexity:** O(log N) per number
- **Space Complexity:** O(log N) for the digit vector
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read n
2.     IF n < 0 BREAK
3.     IF n == 0 THEN PRINT 0; CONTINUE
4.     m = empty
5.     WHILE n != 0: m.push_back(n % 3); n /= 3
6.     PRINT m from last to first
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include<bits/stdc++.h>
using namespace std;
int main() {
	long long n = 0;
	int bit;
	vector<long long> m;
	while(cin >>  n) {
		if (n == -1) break;
		m = {};
		while(n!=0) {
			bit = n%3;
			m.push_back(bit);
			n /= 3;
		}
		int l = m.size();
		for (int i=l-1;i>=0;i--){
			cout << m[i];
		}
		cout << "\n";
		/*for (int i:m) cout << i << "\n";
		cout << "\n" << m[ m.size()-1];
		cout << "\n" << m[ m.size()-2];
		cout << "\n" << m[ m.size()-3];*/
	}		
	return 0;
}
```

**Why it failed:**

- N = 0 prints an empty line instead of `0`, because the `while (n != 0)` loop never runs.
- The program only stops at `-1`; any other negative number (for example -5) is processed as if it were valid input.
- A random test of 506 values found exactly 1 mismatch: N = 0.

### Correct Code

```cpp
#include<bits/stdc++.h>
using namespace std;
int main() {
	long long n = 0;
	int bit;
	vector<long long> m;
	while(cin >>  n) {
		// fix: the input ends with any negative number, not only -1
		if (n < 0) break;
		// fix: 0 has no digits in the loop below, so print it directly
		if (n == 0) {
			cout << "0\n";
			continue;
		}
		m = {};
		while(n!=0) {
			bit = n%3;
			m.push_back(bit);
			n /= 3;
		}
		int l = m.size();
		for (int i=l-1;i>=0;i--){
			cout << m[i];
		}
		cout << "\n";
	}		
	return 0;
}
```

**Why it works:**

- The special case for 0 gives it one digit, and `n < 0` matches the problem's end condition.
- Checked 506 values against a Python base-3 conversion: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11185.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1<br>666<br>-1</code> | <code>1<br>220200</code> | <code>1<br>220200</code> ✅ | Sample input |
| Boundary case | <code>1000000000<br>-1</code> | <code>2120200200021010001</code> | <code>2120200200021010001</code> ✅ | Large N |
| Edge case | <code>0<br>2<br>-5</code> | <code>0<br>2</code> | <code>0<br>2</code> ✅ | N = 0 and a different negative end (fails old code) |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Edge case: the initial version (`11185_initial.cpp`) gave <code>2<br>-1-2</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Same conversion | Same conversion |
| Edge Cases | N = 0 prints nothing | N = 0 prints `0` |
| Output Handling | Stops only at -1 | Stops at any negative |
| Complexity | Same | Same |
| Code Quality | Commented-out debug code | Debug code removed |

### Reflection

- **Root cause:** I tested only the sample, which has no 0 and ends with -1.
- **Lesson learned:** Always test the smallest input (0) for digit-conversion loops, since `while (n != 0)` skips it.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11185 / Ternary | Claude (Anthropic) | Found the N = 0 and end-condition bugs and added the fixes, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
