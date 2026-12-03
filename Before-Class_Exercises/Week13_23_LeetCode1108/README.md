# Code Review Report: LeetCode 1108 - Defanging an IP Address

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 1108 (Regular)
- **Problem Title:** Defanging an IP Address
- **Problem Link:** https://leetcode.com/problems/defanging-an-ip-address/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/1108.cpp](./src/1108.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: a valid IPv4 address such as `1.1.1.1`.
- Output: the same address with every `.` replaced by `[.]`.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Build a new string: copy digits, and write `[.]` for each dot.

### Final Strategy

- Loop over the characters; a digit is copied, a dot becomes `[`, `.`, `]`.
- Edge cases: multi-digit parts like `255`.

### Complexity Analysis

- **Time Complexity:** O(n)
- **Space Complexity:** O(n)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. ans = ""
2. FOR each c in address
3.     IF c is a digit THEN ans += c
4.     ELSE IF c == '.' THEN ans += "[.]"
5. RETURN ans
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// No failing version: the first submission was accepted.
// See Correct Code below.
```

**Why it failed:**

- No rejected version; accepted.
- Note: `c < '10'` is not a digit check. `'10'` is a two-character literal whose value is 12592, so the condition is always true. It still works because the input only has digits and dots; `c <= '9'` is what was meant.

### Correct Code

```cpp
class Solution {
public:
    string defangIPaddr(string address) {
        string ans = "";
        for(int i = 0; i < address.size(); i++) {
            char c = address[i];
            if(c >= '0' && c < '10') ans += c;
            else if(c == '.') {
                ans += "[";
                ans += c;
                ans += "]";
            }
        }
        return ans;
    }
};
```

**Why it works:**

- Digits are copied in order and every dot is wrapped in brackets.

## 6. Test Evidence

Actual results below were produced by compiling `src/1108.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1.1.1.1</code> | <code>1[.]1[.]1[.]1</code> | <code>1[.]1[.]1[.]1</code> ✅ | Example 1 |
| Boundary case | <code>0.0.0.0</code> | <code>0[.]0[.]0[.]0</code> | <code>0[.]0[.]0[.]0</code> ✅ | All zeros |
| Edge case | <code>255.100.50.0</code> | <code>255[.]100[.]50[.]0</code> | <code>255[.]100[.]50[.]0</code> ✅ | Example 2, multi-digit parts |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Copy digits, wrap dots |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** A char literal holds one character: write `'9'`, not `'10'`.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 1108 / Defanging an IP Address | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
