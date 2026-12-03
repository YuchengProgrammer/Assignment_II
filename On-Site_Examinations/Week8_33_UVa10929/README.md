# Code Review Report: UVa 10929 - You can say 11

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10929 (Regular)
- **Problem Title:** You can say 11
- **Problem Link:** https://onlinejudge.org/external/109/10929.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/10929_initial.cpp](./src/10929_initial.cpp)
- **Source Code (Final/Accepted):** [src/10929.cpp](./src/10929.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Midterm problem.
- Input: positive integers, one per line, ending with `0`. A number can have up to 1000 digits.
- Output: `N is a multiple of 11.` or `N is not a multiple of 11.`, printing N exactly as given.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Read the number as `long long` and check `n % 11`.
- This is correct for small numbers, but `long long` only holds about 19 digits, and the input can have 1000.

### Final Strategy

- Read the number as a `string` and compute the remainder digit by digit: r = (r * 10 + digit) % 11.
- This is the same as long division by hand, and r never gets bigger than 10, so there is no overflow.
- Print the original string, so the number appears exactly as in the input.
- Edge cases: very long numbers, small numbers like 11 and 12.

### Complexity Analysis

- **Time Complexity:** O(d) per number, d = number of digits
- **Space Complexity:** O(d) for the string
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read string n AND n != "0"
2.     r = 0
3.     FOR each digit c in n: r = (r * 10 + c) % 11
4.     PRINT n + (r == 0 ? " is a multiple of 11." : " is not a multiple of 11.")
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main() {
	long long n;
	while (cin >> n && n != 0) {
		if(n%11 == 0) cout << n << " is a multiple of 11." << '\n';
		else cout << n << " is not a multiple of 11." << '\n';
	}
	return 0;
}
```

**Why it failed:**

- `long long` overflows (or `cin` fails) for numbers longer than about 19 digits, so long inputs give wrong answers or stop the program.
- It passes the sample because all sample numbers are short.
- A test with 406 numbers (up to 1000 digits) found 400 mismatches.

### Correct Code

```cpp
#include <iostream>
#include <string>
using namespace std;
int main() {
	// fix: the number can have up to 1000 digits, so read it as a string
	string n;
	while (cin >> n && n != "0") {
		// remainder mod 11 digit by digit: (r * 10 + digit) % 11
		int r = 0;
		for (char c : n) r = (r * 10 + (c - '0')) % 11;
		if(r == 0) cout << n << " is a multiple of 11." << '\n';
		else cout << n << " is not a multiple of 11." << '\n';
	}
	return 0;
}
```

**Why it works:**

- Taking `% 11` after every digit keeps the same remainder as the full number, without storing the full number.
- Checked 406 numbers (300 random, 100 known multiples of 11) against Python's big integers: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/10929.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>112233<br>30800<br>2937<br>323455693<br>5038297<br>112234<br>0</code> | <code>112233 is a multiple of 11.<br>30800 is a multiple of 11.<br>2937 is a multiple of 11.<br>323455693 is a multiple of 11.<br>5038297 is a multiple of 11.<br>112234 is not a multiple of 11.</code> | <code>112233 is a multiple of 11.<br>30800 is a multiple of 11.<br>2937 is a multiple of 11.<br>323455693 is a multiple of 11.<br>5038297 is a multiple of 11.<br>112234 is not a multiple of 11.</code> ✅ | Sample input |
| Boundary case | <code>11111111111111111111111111111111111111111<br>0</code> | <code>11111111111111111111111111111111111111111 is not a multiple of 11.</code> | <code>11111111111111111111111111111111111111111 is not a multiple of 11.</code> ✅ | 41 digits (too big for long long) |
| Edge case | <code>11<br>12<br>0</code> | <code>11 is a multiple of 11.<br>12 is not a multiple of 11.</code> | <code>11 is a multiple of 11.<br>12 is not a multiple of 11.</code> ✅ | Smallest multiple / non-multiple |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Boundary case: the initial version (`10929_initial.cpp`) gave no output at all instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | `long long n % 11` | Digit-by-digit remainder on a string |
| Edge Cases | Long numbers overflow | Up to 1000 digits |
| Output Handling | Prints the parsed number | Prints the original string |
| Complexity | Same | Same |
| Code Quality | Short but limited | Same length, no limit |

### Reflection

- **Root cause:** I did not check the input size: the problem allows up to 1000 digits.
- **Lesson learned:** If a number can have hundreds of digits, read it as a string and process it digit by digit.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10929 / You can say 11 | Claude (Anthropic) | Explained the overflow and wrote the string-based corrected version, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
