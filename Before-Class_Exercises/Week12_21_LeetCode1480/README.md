# Code Review Report: LeetCode 1480 - Running Sum of 1d Array

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 1480 (Regular)
- **Problem Title:** Running Sum of 1d Array
- **Problem Link:** https://leetcode.com/problems/running-sum-of-1d-array/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Runtime Error -> Accepted
- **Source Code (Initial/Fail):** [src/1480_initial.cpp](./src/1480_initial.cpp)
- **Source Code (Final/Accepted):** [src/1480.cpp](./src/1480.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: an integer array nums (length 1..1000).
- Output: an array where element i is nums[0] + ... + nums[i].

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Each answer is the previous answer plus the current number.
- First attempt: `vector<int> nnums;` (size 0) and a loop to `i <= nums.size()`.

### Final Strategy

- Create the result with the right size: `vector<int> nnums(nums.size())`.
- nnums[0] = nums[0]; then nnums[i] = nnums[i-1] + nums[i] for i = 1..n-1.
- Edge cases: one element, negative numbers, largest sum (1000 * 10^6 fits in int).

### Complexity Analysis

- **Time Complexity:** O(n)
- **Space Complexity:** O(n) for the result
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. nnums = array of size n
2. nnums[0] = nums[0]
3. FOR i = 1..n-1: nnums[i] = nnums[i-1] + nums[i]
4. RETURN nnums
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        vector<int> nnums;
        nnums[0] = nums[0];
        for(int i = 1; i <= nums.size(); i++) {
            nnums[i] = nnums[i-1] + nums[i];
        }
        return nnums;
    }
};
```

**Why it failed:**

- `vector<int> nnums;` has size 0, so `nnums[0]` writes outside the vector (undefined behaviour; LeetCode reports a runtime error).
- `i <= nums.size()` also reads `nums[n]`, one past the end.
- Because the result depends on memory layout, the old version is not run in the tests below.

### Correct Code

```cpp
class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        vector<int> nnums(nums.size());   // allocate n slots before using []
        nnums[0] = nums[0];
        for (int i = 1; i < nums.size(); i++) {   // valid indices are 0..n-1
            nnums[i] = nnums[i-1] + nums[i];
        }
        return nnums;
    }
};
```

**Why it works:**

- The vector has n slots before `[]` is used, and the loop only touches indices 0..n-1.

## 6. Test Evidence

Actual results below were produced by compiling `src/1480.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1 2 3 4</code> | <code>1 3 6 10</code> | <code>1 3 6 10</code> ✅ | Example 1 |
| Boundary case | <code>5</code> | <code>5</code> | <code>5</code> ✅ | Single element |
| Edge case | <code>-1 -2 3</code> | <code>-1 -3 0</code> | <code>-1 -3 0</code> ✅ | Negative numbers |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Empty vector, `<=` bound | Sized vector, `<` bound |
| Edge Cases | Writes out of range | All valid indices |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | Two indexing bugs | Correct size and bound |

### Reflection

- **Root cause:** I used `[]` on an empty vector; `[]` does not create elements.
- **Lesson learned:** Give a vector its size first (or use `push_back`), and loop with `i < size()`.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 1480 / Running Sum of 1d Array | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
