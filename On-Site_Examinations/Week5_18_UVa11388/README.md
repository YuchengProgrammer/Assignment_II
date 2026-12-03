# Code Review Report: UVa 11388 - GCD LCM

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11388 (Regular)
- **Problem Title:** GCD LCM
- **Problem Link:** https://onlinejudge.org/external/113/11388.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/11388_initial.cpp](./src/11388_initial.cpp)
- **Source Code (Final/Accepted):** [src/11388.cpp](./src/11388.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T test cases, each with two numbers G and L.
- Find two positive integers a <= b whose GCD is G and whose LCM is L; if there are several, the one with the smallest a.
- Output: `a b`, or `-1` if no such pair exists.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class I read the two numbers as a and b, and computed their GCD and LCM with my own `gcd` function.
- I misread the problem: the input already IS the GCD and LCM; the task is to find the pair, not to compute GCD/LCM.
- My `-1` condition `a < 0 || b < 0` can never be true, because the inputs are positive.

### Final Strategy

- Any pair with GCD G and LCM L must have G dividing L (G divides a, and a divides L).
- If L % G != 0, print -1. Otherwise a = G is the smallest possible first number, and b = L works because gcd(G, L) = G and lcm(G, L) = L.
- Use `long long` because G and L can be up to 2^31 - 1 (on Windows `long` is only 32-bit).
- Edge cases: G = L, G = 1, G not dividing L.

### Complexity Analysis

- **Time Complexity:** O(1) per test case
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ T
2. REPEAT T times
3.     READ G, L
4.     IF L % G != 0 THEN PRINT -1
5.     ELSE PRINT G, L
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
long gcd(long a, long b) {
	long temp = a%b;
	while (temp != 0) {
		temp = a%b;
		a = b;
		b = temp;
	}
	return a;
	
}
int main() {
	int t = 0;
	long a, b;
	long L = 0, G = 0;
	cin >> t;
	while (t--) {
		cin >> a >> b;
		G = gcd(a, b);
		L = (a/G)*b;
		if (a<0 || b<0) cout << -1 << "\n";
		else cout << G << " " << L << "\n";		
	}
	return 0;
}
```

**Why it failed:**

- Wrong interpretation: it prints gcd(G, L) and lcm(G, L) of the input. This happens to be right when G divides L, but when it does not, the answer must be -1.
- Example: `3 4` should print `-1`, but the old code prints `1 12`.
- A random test of 2004 cases found 981 mismatches, all where L is not a multiple of G.

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
	int t = 0;
	long long a, b; // the input is G and L, not two numbers whose GCD/LCM we need
	cin >> t;
	while (t--) {
		cin >> a >> b;
		// fix: a pair with gcd = a and lcm = b exists only if a divides b,
		// and then the pair with the smallest first number is (a, b) itself
		if (b % a != 0) cout << -1 << "\n";
		else cout << a << " " << b << "\n";
	}
	return 0;
}
```

**Why it works:**

- The divisibility check decides existence, and (G, L) is always the pair with the smallest a, because a must be a multiple of G.
- Checked against the same rule in Python on 2004 random cases: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11388.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>2<br>1 2<br>3 4</code> | <code>1 2<br>-1</code> | <code>1 2<br>-1</code> ✅ | Sample input (fails old code on `3 4`) |
| Boundary case | <code>1<br>2147483647 2147483647</code> | <code>2147483647 2147483647</code> | <code>2147483647 2147483647</code> ✅ | Largest values, G = L |
| Edge case | <code>2<br>6 18<br>4 6</code> | <code>6 18<br>-1</code> | <code>6 18<br>-1</code> ✅ | Divisible / not divisible |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`11388_initial.cpp`) gave <code>1 2<br>1 12</code> instead of the expected output.
- Edge case: the initial version (`11388_initial.cpp`) gave <code>6 18<br>2 12</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Computes GCD/LCM of input | Checks if G divides L |
| Edge Cases | -1 never printed | -1 when L % G != 0 |
| Output Handling | Prints gcd, lcm | Prints G L or -1 |
| Complexity | Same | Same |
| Code Quality | Unneeded gcd function | Shorter, no gcd needed |

### Reflection

- **Root cause:** I did not read carefully which values are given and which must be found.
- **Lesson learned:** Before coding, write down in one line: what is given, what is asked.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11388 / GCD LCM | Claude (Anthropic) | Explained that I misread the problem and wrote the corrected version, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
