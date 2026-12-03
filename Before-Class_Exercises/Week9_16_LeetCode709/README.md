# Code Review Report: LeetCode 709 - To Lower Case

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 709 (Regular)
- **Problem Title:** To Lower Case
- **Problem Link:** https://leetcode.com/problems/to-lower-case/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/709.cpp](./src/709.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: a string s of printable ASCII characters.
- Output: the same string with every uppercase letter changed to lowercase.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Go through the string and convert each character.
- Risk: changing a copy of each character instead of the character in the string.

### Final Strategy

- `for (char &c : s)` takes each character by reference, so `c = tolower(c)` changes the string itself.
- `tolower` leaves digits, symbols and lowercase letters unchanged.
- Edge cases: no letters, already lowercase, mixed text.

### Complexity Analysis

- **Time Complexity:** O(n)
- **Space Complexity:** O(1) extra (the string is changed in place)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. FOR each character c in s (by reference)
2.     c = tolower(c)
3. RETURN s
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
    string toLowerCase(string s) {
        for(char &c : s) {
            c = tolower(c);
        }
        return s;
    }
};
```

**Why it works:**

- The `&` makes `c` refer to the real character in `s`; without it, only a copy would change and `s` would stay the same.

## 6. Test Evidence

Actual results below were produced by compiling `src/709.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>Hello</code> | <code>hello</code> | <code>hello</code> ✅ | Example 1 |
| Boundary case | <code>LOVELY</code> | <code>lovely</code> | <code>lovely</code> ✅ | All uppercase |
| Edge case | <code>a1B2-C!</code> | <code>a1b2-c!</code> | <code>a1b2-c!</code> ✅ | Digits and symbols unchanged |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Range-for by reference |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Use `&` in a range-for loop when the loop needs to modify the elements.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 709 / To Lower Case | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
