# Code Review Report: LeetCode 258 - Add Digits

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 258 (Regular)
- **Problem Title:** Add Digits
- **Problem Link:** https://leetcode.com/problems/add-digits/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/258.cpp](./src/258.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: a non-negative integer num (0 to 2^31 - 1).
- Output: the single digit left after repeatedly adding all digits.
- Core task: repeated digit sum (digital root).

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Add all digits with a loop, then repeat until one digit remains (two nested loops).
- I looked for a shorter way to shrink the number each step.

### Final Strategy

- Each step replace num by `num / 10 + num % 10` (the number without its last digit, plus the last digit) until it is a single digit.
- This is not the full digit sum in one step, but it keeps the same remainder mod 9 and always gets smaller, so it ends at the same single digit.
- Edge cases: 0 (returns 0), a number that is already one digit.

### Complexity Analysis

- **Time Complexity:** O(log num): each step makes the number about 10 times smaller
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. s = num
2. WHILE s > 9
3.     s = num % 10 + num / 10
4.     num = s
5. RETURN s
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
class Solution {
public:
    int addDigits(int num) {
        int s = num;
        while (s>9)
        {
        s = num%10;
        s += num/10;
        num = s;
        }
        return s;
    }
};
```

**Why it works:**

- num = 10 * (num / 10) + num % 10, and 10 leaves remainder 1 mod 9, so `num / 10 + num % 10` has the same remainder mod 9 as num.
- The value strictly decreases while it has two or more digits, so the loop ends at the digital root.

## 6. Test Evidence

Actual results below were produced by compiling `src/258.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>38</code> | <code>2</code> | <code>2</code> ✅ | Example 1 |
| Boundary case | <code>0<br>2147483647</code> | <code>0<br>1</code> | <code>0<br>1</code> ✅ | Range limits |
| Edge case | <code>9<br>99</code> | <code>9<br>9</code> | <code>9<br>9</code> ✅ | Already one digit / multiple of 9 |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | num/10 + num%10 per step |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Taking the last digit off and adding it back keeps the remainder mod 9; this is why the digital root works.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 258 / Add Digits | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
