# Code Review Report: LeetCode 1342 - Number of Steps to Reduce a Number to Zero

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 1342 (Regular)
- **Problem Title:** Number of Steps to Reduce a Number to Zero
- **Problem Link:** https://leetcode.com/problems/number-of-steps-to-reduce-a-number-to-zero/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/1342.cpp](./src/1342.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: a non-negative integer num (0 to 10^6).
- Output: how many steps it takes to reach 0.
- Rule: each step, if num is even divide it by 2, otherwise subtract 1.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Simulate exactly what the problem says with a loop and a step counter.
- Risk: forgetting the num = 0 case (answer 0 steps).

### Final Strategy

- `while (num != 0)`: halve when even, subtract 1 when odd, count every step.
- The loop condition is checked first, so num = 0 returns 0 without entering the loop.
- Edge cases: 0, 1, a power of two.

### Complexity Analysis

- **Time Complexity:** O(log num): every two steps at least halve the number
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. i = 0
2. WHILE num != 0
3.     IF num % 2 == 0 THEN num /= 2 ELSE num -= 1
4.     i++
5. RETURN i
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
    int numberOfSteps(int num) {
        int i = 0;
        while (num != 0)
        {
            if (num%2 == 0)
            {
                num /=2;
            }
            else
            {
                num = (num-1);
            }
            i++;
        }
        return i;
    }
};
```

**Why it works:**

- The loop follows the rule exactly, and the counter is increased once per operation.
- Each halving cuts the number in half, so even 10^6 needs only about 40 steps.

## 6. Test Evidence

Actual results below were produced by compiling `src/1342.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>14<br>8</code> | <code>6<br>4</code> | <code>6<br>4</code> ✅ | Examples 1 and 2 |
| Boundary case | <code>0<br>1000000</code> | <code>0<br>26</code> | <code>0<br>26</code> ✅ | Range limits |
| Edge case | <code>1<br>123</code> | <code>1<br>12</code> | <code>1<br>12</code> ✅ | Smallest positive / Example 3 |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Direct simulation |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** When the rule is given step by step, a direct simulation is often enough; check the complexity first.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 1342 / Number of Steps to Reduce a Number to Zero | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
