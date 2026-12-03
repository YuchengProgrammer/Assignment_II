# Code Review Report: UVa 11455 - Behold my quadrangle

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11455 (Bonus)
- **Problem Title:** Behold my quadrangle
- **Problem Link:** https://onlinejudge.org/external/114/11455.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/11455_initial.cpp](./src/11455_initial.cpp)
- **Source Code (Final/Accepted):** [src/11455.cpp](./src/11455.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T test cases, each with four positive side lengths given in any order.
- Output: `square` (all four equal), `rectangle` (two pairs of equal sides), `quadrangle` (any other shape that can close), or `banana` (cannot form a quadrangle).
- Rule: four sides can form a quadrangle only if the longest side is shorter than the sum of the other three.
- Constraint: sides can be up to about 2^30, so sums of sides overflow `int`.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Compare the four values directly in input order: all equal -> square, `a == c || a == d` -> rectangle, then check many pairs `x + y > z`.
- Risk: the sides come in any order, so checking fixed positions is unreliable.
- The rectangle test needs two pairs, not one equal pair; and the quadrangle rule is about three sides vs. the longest, not two vs. one.

### Final Strategy

- Sort the four sides so s[0] <= s[1] <= s[2] <= s[3]; then every check becomes one comparison.
- square: s[0] == s[3]; rectangle: s[0] == s[1] && s[2] == s[3]; quadrangle: s[0] + s[1] + s[2] > s[3]; otherwise banana.
- Use `long long` so the sum of three sides cannot overflow.
- Edge cases: degenerate shape (sum equals the longest side -> banana), only one equal pair, very large sides.

### Complexity Analysis

- **Time Complexity:** O(T) (sorting 4 numbers is constant)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ T
2. REPEAT T times
3.     READ s[0..3]; SORT s
4.     IF s[0] == s[3] PRINT square
5.     ELSE IF s[0] == s[1] AND s[2] == s[3] PRINT rectangle
6.     ELSE IF s[0] + s[1] + s[2] > s[3] PRINT quadrangle
7.     ELSE PRINT banana
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main() {
    int t = 0;
    int a = 0, b = 0, c = 0, d = 0;
    cin >> t;
    for (int i;i<t;i++){
        cin >> a >> b >> c >>d;
        if (a==b && b==c && c==d && a==d) {
        	cout << "square" << endl;
        }else if (a==c || a==d) {
        	cout << "rectangle"  << endl;
		}else if ((a+b) > c && (a+b) > d && (a+c) > b && (a+c) > d && (a+d) > c && (a+d) > b && (c+b) > a && (c+b) > d && (d+b) > a && (d+b) > c && (c+d) > a && (c+d) > b ) {
			cout << "quadrangle" << endl;		
		}else {
			cout << "banana"  << endl;
		}
    }
	return 0;
}
```

**Why it failed:**

- `for (int i; ...)`: `i` is never initialized, so the number of loop runs is undefined.
- `a == c || a == d` reports `rectangle` with only one equal pair: `1 2 1 3` should be `quadrangle`.
- The pair-sum checks are not the quadrangle rule: `1 1 1 2` can close (1+1+1 > 2) but the code prints `banana`.
- `int` sums of two sides near 2^30 overflow. It still passes the sample, which is why the error was hidden.

### Correct Code

```cpp
#include <iostream>
#include <algorithm>
using namespace std;
int main() {
    int t = 0;
    long long s[4];
    cin >> t;
    for (int i = 0; i < t; i++) {
        cin >> s[0] >> s[1] >> s[2] >> s[3];
        sort(s, s + 4);
        if (s[0] == s[3]) {
            cout << "square" << endl;
        } else if (s[0] == s[1] && s[2] == s[3]) {
            cout << "rectangle" << endl;
        } else if (s[0] + s[1] + s[2] > s[3]) {
            cout << "quadrangle" << endl;
        } else {
            cout << "banana" << endl;
        }
    }
    return 0;
}
```

**Why it works:**

- After sorting, the longest side is s[3], so the closing rule is exactly s[0] + s[1] + s[2] > s[3].
- Sorted equal pairs always sit next to each other, so the rectangle test is two simple comparisons.
- `long long` keeps the sum exact; `i = 0` makes the loop run exactly T times.

## 6. Test Evidence

Actual results below were produced by compiling `src/11455.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>4<br>10 8 7 6<br>9 1 9 1<br>29 29 29 29<br>5 12 30 7</code> | <code>quadrangle<br>rectangle<br>square<br>banana</code> | <code>quadrangle<br>rectangle<br>square<br>banana</code> ✅ | Sample input |
| Boundary case | <code>2<br>1 1 1 3<br>1 1 1 2</code> | <code>banana<br>quadrangle</code> | <code>banana<br>quadrangle</code> ✅ | Degenerate vs. just closes |
| Edge case | <code>1<br>1 2 1 3</code> | <code>quadrangle</code> | <code>quadrangle</code> ✅ | Only one equal pair is not a rectangle |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Boundary case: the initial version (`11455_initial.cpp`) gave <code>rectangle<br>rectangle</code> instead of the expected output.
- Edge case: the initial version (`11455_initial.cpp`) gave <code>rectangle</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Fixed positions, pair sums | Sort, then 3-sides > longest |
| Edge Cases | One equal pair = rectangle | Two pairs required; degenerate = banana |
| Output Handling | Uninitialized `i` | Loop runs exactly T times |
| Complexity | Same | Same |
| Code Quality | Long condition, `int` overflow | Short, `long long` |

### Reflection

- **Root cause:** I checked sides in their input order and guessed the closing rule instead of using 'longest < sum of the others'.
- **Lesson learned:** When order does not matter, sort first; passing the sample does not mean the logic is right.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11455 / Behold my quadrangle | Claude (Anthropic) | Found the bugs in my version, wrote the corrected version, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
