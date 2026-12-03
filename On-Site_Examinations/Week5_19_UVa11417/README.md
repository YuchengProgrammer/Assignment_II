# Code Review Report: UVa 11417 - GCD

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11417 (Bonus)
- **Problem Title:** GCD
- **Problem Link:** https://onlinejudge.org/external/114/11417.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/11417.cpp](./src/11417.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: numbers N (1 < N < 501), one per line, ending with 0.
- Output: G = the sum of GCD(i, j) over all pairs 1 <= i < j <= N.
- Core task: implement GCD and add it up over every pair.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- The problem statement already gives the double loop, so the main work is a correct GCD function.
- Risk: writing the Euclidean algorithm with the variables updated in the wrong order.

### Final Strategy

- Euclidean algorithm with a loop: repeatedly replace (a, b) by (b, a % b) until the remainder is 0; the last non-zero value is the GCD.
- Double loop i from 1 to N-1, j from i+1 to N, add GCD(i, j).
- Edge cases: N = 2 (one pair), N = 500 (largest; the sum 442011 fits in `int`).

### Complexity Analysis

- **Time Complexity:** O(N^2 log N) per N: about 125,000 pairs for N = 500
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. FUNCTION GCD(a, b): temp = a % b; WHILE temp != 0: temp = a % b; a = b; b = temp; RETURN a
2. WHILE read N AND N != 0
3.     G = 0
4.     FOR i = 1..N-1, FOR j = i+1..N: G += GCD(i, j)
5.     PRINT G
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
long GCD(long a, long b) {
	long temp = a%b;
	while (temp != 0) {
		temp = a%b;
		a = b;
		b = temp;
	}
	return a;
	
}

int main() {
	int N = 0;
	while (cin >> N) {
		if (N == 0) break;
		int G=0;
		for(int i=1;i<N;i++) {
			for(int j=i+1;j<=N;j++) {
			G+=GCD(i,j);
			}
		}
		cout << G << "\n";
	}
	return 0;
}
```

**Why it works:**

- Each loop step keeps gcd(a, b) unchanged (gcd(a, b) = gcd(b, a % b)) and makes b smaller, so it ends with b = 0 and a = the GCD.
- Note: my GCD assumes a % b != 0 at the start. Here i < j always holds, so i % j = i is never 0 and the function is always called correctly.
- Checked every N from 2 to 500 against Python's `math.gcd`: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11417.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>10<br>100<br>500<br>0</code> | <code>67<br>13015<br>442011</code> | <code>67<br>13015<br>442011</code> ✅ | Sample input |
| Boundary case | <code>2<br>0</code> | <code>1</code> | <code>1</code> ✅ | Smallest N (one pair) |
| Edge case | <code>3<br>4<br>0</code> | <code>3<br>7</code> | <code>3<br>7</code> ✅ | Small cases checked by hand |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Euclid + double loop |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** The Euclidean algorithm gcd(a, b) = gcd(b, a % b) is short and fast; know which argument order your version expects.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11417 / GCD | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
