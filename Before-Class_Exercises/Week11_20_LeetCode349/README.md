# Code Review Report: LeetCode 349 - Intersection of Two Arrays

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 349 (Regular)
- **Problem Title:** Intersection of Two Arrays
- **Problem Link:** https://leetcode.com/problems/intersection-of-two-arrays/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/349.cpp](./src/349.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: two integer arrays nums1 and nums2.
- Output: the values that appear in both, each only once, in any order (the test harness sorts them).

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Put nums1 in a set, then check each value of nums2.
- Risk: the same common value appearing twice in the answer.

### Final Strategy

- `s1` holds the values of nums1; common values go into a second set `same`, so duplicates are removed automatically.
- Edge cases: no common values, many repeated values.

### Complexity Analysis

- **Time Complexity:** O(n + m) average
- **Space Complexity:** O(n)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. s1 = set(nums1); same = {}
2. FOR each x in nums2
3.     IF x in s1 THEN insert x into same
4. RETURN same as vector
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
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> s1(nums1.begin(), nums1.end());
        unordered_set<int> same;

        for(int i : nums2) {
            if(s1.count(i)) {
                same.insert(i);
            }
        }
        return vector<int>(same.begin(), same.end());
    }
};
```

**Why it works:**

- Using a set for the result means each common value is stored once, even if it appears many times in nums2.

## 6. Test Evidence

Actual results below were produced by compiling `src/349.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1 2 2 1<br>2 2</code> | <code>2</code> | <code>2</code> ✅ | Example 1 |
| Boundary case | <code>1 2<br>3 4</code> | (empty line) | (empty line) ✅ | No common values |
| Edge case | <code>4 9 5<br>9 4 9 8 4</code> | <code>4 9</code> | <code>4 9</code> ✅ | Example 2, repeated values |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Two unordered_sets |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** When the answer must have unique values, collect it in a set.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 349 / Intersection of Two Arrays | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
