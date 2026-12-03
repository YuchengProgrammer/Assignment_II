# Code Review Report: LeetCode 771 - Jewels and Stones

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 771 (Regular)
- **Problem Title:** Jewels and Stones
- **Problem Link:** https://leetcode.com/problems/jewels-and-stones/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/771.cpp](./src/771.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: a string `jewels` (each letter is a jewel type, all different) and a string `stones` (the stones I have).
- Output: how many of my stones are jewels. Letters are case-sensitive (`a` and `A` are different).

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- For every jewel type, go through all stones and count matches.
- My first idea (kept as a comment) used `jewels.find(i)` while looping over `jewels` itself, which always finds the letter, so it was counting the wrong thing.

### Final Strategy

- Two nested loops: for each jewel letter, count how many stones are equal to it.
- Because the jewel letters are all different, each stone is counted at most once.
- Edge cases: no jewels among the stones, upper vs lower case.

### Complexity Analysis

- **Time Complexity:** O(J * S), at most 50 * 50 comparisons
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. cnt = 0
2. FOR each i in jewels
3.     FOR each j in stones
4.         IF i == j THEN cnt++
5. RETURN cnt
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// No failing version: the first submission was accepted.
// See Correct Code below.
```

**Why it failed:**

- No rejected version; the final submission was accepted.
- The commented-out attempt loops over `jewels` and searches `jewels`, so it would just return the number of jewel types; it should have looped over `stones`.

### Correct Code

```cpp
class Solution {
public:
    int numJewelsInStones(string jewels, string stones) {
        int cnt = 0;

        //找到包含並記數
        for(char i : jewels) {
            for(char j : stones)
                if(i == j) {
                    cnt++;
                }
        }
        //找到包含
        /*for(char i : jewels) {
            if(jewels.find(i) != string::npos) {
                cnt ++;
            }
        }*/
        return cnt; 
    }
};
```

**Why it works:**

- Every (jewel, stone) pair is compared once, and jewel letters are unique, so each matching stone adds exactly 1.

## 6. Test Evidence

Actual results below were produced by compiling `src/771.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>aA aAAbbbb</code> | <code>3</code> | <code>3</code> ✅ | Example 1 |
| Boundary case | <code>z ZZ</code> | <code>0</code> | <code>0</code> ✅ | Example 2: case-sensitive |
| Edge case | <code>abc abcabc</code> | <code>6</code> | <code>6</code> ✅ | Every stone is a jewel |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Nested loops |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Make sure the loop goes over the right string: here every stone has to be checked.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 771 / Jewels and Stones | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
