# Code Review Report: LeetCode 557 - Reverse Words in a String III

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 557 (Regular)
- **Problem Title:** Reverse Words in a String III
- **Problem Link:** https://leetcode.com/problems/reverse-words-in-a-string-iii/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/557.cpp](./src/557.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: a sentence s; words are separated by single spaces, with no leading or trailing spaces.
- Output: the sentence with the letters of each word reversed, keeping the word order and spaces.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Split the sentence into words, reverse each word, then join them again with spaces.
- Risk: an extra space at the start or end when joining.

### Final Strategy

- Read words with `stringstream >>`, reverse each with `std::reverse`, and append to the result.
- A flag `f` marks the first word, so a space is added only before the second and later words.
- Edge cases: a single word, single-letter words.

### Complexity Analysis

- **Time Complexity:** O(n)
- **Space Complexity:** O(n) for the result
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. ss = stringstream(s); s = ""; first = true
2. WHILE ss >> w
3.     reverse(w)
4.     IF first THEN s += w; first = false ELSE s += " " + w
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
    string reverseWords(string s) {
        stringstream ss(s);
        string w;
        bool f = true;
        s = "";
        while(ss >> w) {
            reverse(w.begin(), w.end());
            if(f) {
                s += w;
                f = false;
            }else {
                s += " " + w;
            }
        }
        return s;
    }
};
```

**Why it works:**

- `stringstream >>` gives each word, reversing a word does not change the word order, and the flag puts exactly one space between words.

## 6. Test Evidence

Actual results below were produced by compiling `src/557.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>Let&#x27;s take LeetCode contest</code> | <code>s&#x27;teL ekat edoCteeL tsetnoc</code> | <code>s&#x27;teL ekat edoCteeL tsetnoc</code> ✅ | Example 1 |
| Boundary case | <code>a</code> | <code>a</code> | <code>a</code> ✅ | Single one-letter word |
| Edge case | <code>Mr Ding</code> | <code>rM gniD</code> | <code>rM gniD</code> ✅ | Example 2 |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | stringstream + reverse |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** `stringstream` is an easy way to split a sentence into words.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 557 / Reverse Words in a String III | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
