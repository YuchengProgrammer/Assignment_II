# Code Review Report: LeetCode 2114 - Maximum Number of Words Found in Sentences

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 2114 (Regular)
- **Problem Title:** Maximum Number of Words Found in Sentences
- **Problem Link:** https://leetcode.com/problems/maximum-number-of-words-found-in-sentences/
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/2114.cpp](./src/2114.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: a list of sentences (lowercase words separated by single spaces, no leading or trailing spaces).
- Output: the largest number of words in one sentence.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Words = spaces + 1, because words are separated by exactly one space.

### Final Strategy

- For each sentence count the spaces, add 1, and keep the maximum.
- Edge cases: a one-word sentence, the longest sentence last.

### Complexity Analysis

- **Time Complexity:** O(total characters)
- **Space Complexity:** O(1) extra
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. best = 0
2. FOR each sentence s
3.     cnt = 1 + number of spaces in s
4.     best = max(best, cnt)
5. RETURN best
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
- The extra `c == '_'` check never matches (sentences have no underscores), so it can be removed.

### Correct Code

```cpp
class Solution {
public:
    int mostWordsFound(vector<string>& sentences) {
        int cnt, cntMax = 0;
        for(string s : sentences) {
            char c;
            cnt = 1;
            for(int i = 0; i < s.size(); i++) {
                c = s[i];
                if(c == ' ' || c == '_') cnt++;
            }
            if(cnt > cntMax) cntMax = cnt;

        }
        return cntMax;
    }
};
```

**Why it works:**

- Single spaces between words mean the word count is always the space count plus one.

## 6. Test Evidence

Actual results below were produced by compiling `src/2114.cpp` with g++ and running each input (the LeetCode `Solution` class was wrapped in a small `main` that reads the inputs).

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>alice and bob love leetcode<br>i think so too<br>this is great thanks very much</code> | <code>6</code> | <code>6</code> ✅ | Example 1 |
| Boundary case | <code>hello</code> | <code>1</code> | <code>1</code> ✅ | One one-word sentence |
| Edge case | <code>please wait<br>continue to fight<br>continue to win</code> | <code>3</code> | <code>3</code> ✅ | Example 2, tie |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Count spaces + 1 |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Use the input rules (single spaces) to turn word counting into space counting.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| LeetCode 2114 / Maximum Number of Words Found in Sentences | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
