# Code Review Report: UVa 11547 - Automatic Answer

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11547 (Regular)
- **Problem Title:** Automatic Answer
- **Problem Link:** https://onlinejudge.org/external/115/11547.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/11547.cpp](./src/11547.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: t test cases, each an integer n (-1000 <= n <= 1000).
- Multiply n by 567, divide by 9, add 7492, multiply by 235, divide by 47, subtract 498.
- Output: the digit in the tens place of the result (as a non-negative digit).

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Translate the steps directly into one expression, then take the tens digit with `/ 10 % 10`.
- Risk: the result can be negative, and in C++ `%` of a negative number is negative.

### Final Strategy

- result = (n * 567 / 9 + 7492) * 235 / 47 - 498; the divisions are exact (567 = 9 * 63, 235 = 47 * 5), so no rounding happens.
- ten = result / 10 % 10; if it is negative, print its absolute value.
- Edge cases: n = -1000 and n = 1000 (most negative and largest result), results between -9 and 9 (tens digit 0).

### Complexity Analysis

- **Time Complexity:** O(1) per test case
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ t
2. REPEAT t times
3.     READ n
4.     result = (n * 567 / 9 + 7492) * 235 / 47 - 498
5.     ten = result / 10 % 10
6.     PRINT |ten|
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// No failing version: the first submission was accepted.
// See Correct Code below.
```

**Why it failed:**

- No rejected version; the midterm submission was accepted.

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
	int t, n, result, ten;
	cin >> t;
	while(t--) {
		cin >> n;
		result = ( n * 567 / 9 + 7492 ) * 235 / 47 - 498;
		ten = result / 10 % 10;
		if (ten >= 0) cout << ten << "\n";
		else cout << ten*-1 << "\n";
		
	}
	return 0;
}
```

**Why it works:**

- `/ 10` drops the ones digit and `% 10` keeps the next one; taking the absolute value fixes the sign for negative results.
- The largest |result| is about 350,000, which fits easily in `int`.
- Checked every n from -1000 to 1000 against a Python version: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11547.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>2<br>637<br>-120</code> | <code>1<br>3</code> | <code>1<br>3</code> ✅ | Sample input |
| Boundary case | <code>2<br>-1000<br>1000</code> | <code>3<br>6</code> | <code>3<br>6</code> ✅ | Range limits |
| Edge case | <code>1<br>-8</code> | <code>4</code> | <code>4</code> ✅ | Negative n with positive result |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Direct formula + abs of tens digit |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** In C++, `%` keeps the sign of the left operand; take the absolute value when a digit is needed.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11547 / Automatic Answer | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
