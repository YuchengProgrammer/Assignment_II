# Code Review Report: LeetCode 217 - Contains Duplicate

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 217 (Regular)
- **Problem Title:** Contains Duplicate
- **Problem Link:** https://leetcode.com/problems/contains-duplicate/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/217.cpp](./src/217.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: an integer array nums.
- Output: `true` if some value appears at least twice, otherwise `false`.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Compare every pair: O(n^2), too slow for n up to 100,000.
- Better: remember the values already seen.

### Final Strategy

- Keep an `unordered_set` of seen values; if the current value is already in it, return `true` at once.
- Edge cases: a single element, duplicates at the very end, negative numbers.

### Complexity Analysis

- **Time Complexity:** O(n) average
- **Space Complexity:** O(n)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. seen = {}
2. FOR each x in nums
3.     IF x in seen THEN RETURN true
4.     insert x into seen
5. RETURN false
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
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;

        for(int i : nums) {
            if(seen.count(i)) {
                return true;
            }
            seen.insert(i);
        }
        return false;
    }
};
```

**Why it works:**

- A value is reported as soon as it is seen the second time; if the loop ends, all values were different.

## 6. Test Evidence

Actual results below were produced by compiling `src/217.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1 2 3 1</code> | <code>true</code> | <code>true</code> ✅ | Example 1 |
| Boundary case | <code>7</code> | <code>false</code> | <code>false</code> ✅ | Single element |
| Edge case | <code>-1 2 3 4 -1</code> | <code>true</code> | <code>true</code> ✅ | Negative duplicate at the end |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | unordered_set of seen values |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** A hash set turns 'have I seen this before?' into an O(1) check.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 217 / Contains Duplicate | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
