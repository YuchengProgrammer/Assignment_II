# Code Review Report: LeetCode 1323 - Maximum 69 Number

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 1323 (Regular)
- **Problem Title:** Maximum 69 Number
- **Problem Link:** https://leetcode.com/problems/maximum-69-number/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Incomplete -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/1323_initial.cpp](./src/1323_initial.cpp)
- **Source Code (Final/Accepted):** [src/1323.cpp](./src/1323.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: a positive integer num (1 to 10^4) made only of the digits 6 and 9.
- Output: the largest number possible after changing at most one digit (6 to 9 or 9 to 6).
- Core task: decide which single digit to change.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Split the number into its digits and store them in an array `int digit[4]` (num has at most 4 digits).
- I declared the array but did not finish: no digits were extracted and nothing was returned.
- Open question at the start: which digit to change to get the maximum.

### Final Strategy

- Greedy: changing a 6 into 9 increases the number, and the higher the digit position the bigger the gain, so change only the first 6 from the left.
- Extract digits with `% 10` and `/ 10` (lowest first), scan from the highest index, change the first 6, then rebuild with `result * 10 + digit`.
- Edge cases: no 6 at all (return unchanged), single digit, all 6s.

### Complexity Analysis

- **Time Complexity:** O(d), d = number of digits (at most 4)
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. n = 0
2. WHILE num > 0: digit[n++] = num % 10; num /= 10
3. FOR i = n-1 down to 0: IF digit[i] == 6 THEN digit[i] = 9; BREAK
4. result = 0
5. FOR i = n-1 down to 0: result = result * 10 + digit[i]
6. RETURN result
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
class Solution {
public:
    int maximum69Number (int num) {
        int digit[4] = {0};
        
    }
};
```

**Why it failed:**

- Incomplete: the function only declares `digit[4]` and has no `return`, so it does not produce an answer (undefined result).
- Missing parts: extracting the digits, choosing the first 6, and rebuilding the number.

### Correct Code

```cpp
class Solution {
public:
    int maximum69Number (int num) {
        int digit[4] = {0};
        int n = 0;
        // store the digits, lowest digit first
        while (num > 0) {
            digit[n++] = num % 10;
            num /= 10;
        }
        // from the highest digit, change the first 6 into 9
        for (int i = n - 1; i >= 0; i--) {
            if (digit[i] == 6) {
                digit[i] = 9;
                break;
            }
        }
        // rebuild the number
        int result = 0;
        for (int i = n - 1; i >= 0; i--) {
            result = result * 10 + digit[i];
        }
        return result;
    }
};
```

**Why it works:**

- The leftmost 6 has the highest place value, so turning it into 9 gives the largest gain; changing any 9 would only make the number smaller.
- `break` makes sure at most one digit is changed.

## 6. Test Evidence

Actual results below were produced by compiling `src/1323.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>9669</code> | <code>9969</code> | <code>9969</code> ✅ | Example 1 |
| Boundary case | <code>9999<br>6</code> | <code>9999<br>9</code> | <code>9999<br>9</code> ✅ | No 6 / single digit |
| Edge case | <code>6666<br>9996</code> | <code>9666<br>9999</code> | <code>9666<br>9999</code> ✅ | Only first 6 changes; 6 in last place |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- All cases: the initial version (`1323_initial.cpp`) has no `return` statement, so it never returns a valid answer for any input.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Only declared the array | Extract, change first 6, rebuild |
| Edge Cases | Not handled | No 6, single digit |
| Output Handling | No return | Returns rebuilt number |
| Complexity | Same | Same |
| Code Quality | Unfinished | Same `digit[4]` idea, completed |

### Reflection

- **Root cause:** I knew to split the digits but had not worked out the greedy rule (change the leftmost 6).
- **Lesson learned:** For 'maximum after one change' problems, think about which position has the largest place value.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 1323 / Maximum 69 Number | Claude (Anthropic) | Completed my unfinished in-class version (same digit-array idea) and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
