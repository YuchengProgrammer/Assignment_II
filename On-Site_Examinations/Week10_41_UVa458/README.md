# Code Review Report: UVa 458 - The Decoder

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 458 (Regular)
- **Problem Title:** The Decoder
- **Problem Link:** https://onlinejudge.org/external/4/458.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted (passes local tests)
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/458.cpp](./src/458.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: encoded lines of text until EOF.
- Output: the decoded lines. Every character was encoded by adding 7 to its ASCII code, so decoding subtracts 7.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Find the rule from the sample: `1` -> `*`, `J` -> `C`, both differ by 7.

### Final Strategy

- Read each whole line with `getline` (so no character is skipped), print `c - 7` for every character, then a newline.
- `char(c - 7)` makes `cout` print a character instead of a number.
- Edge cases: an empty line, characters that decode to a space (`'` -> space).

### Complexity Analysis

- **Time Complexity:** O(L), L = total characters
- **Space Complexity:** O(line length)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE getline(line)
2.     FOR each c in line: PRINT char(c - 7)
3.     PRINT newline
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// No failing version: the first submission was accepted.
// See Correct Code below.
```

**Why it failed:**

- No rejected version recorded.

### Correct Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() 
{
    string l;
    while(getline(cin, l)) {
        for(char c : l) cout << char(c - 7);
        cout << "\n";
    }
    return 0;
}
```

**Why it works:**

- Subtracting 7 undoes the encoding exactly, and `getline` keeps every character of the line.

## 6. Test Evidence

Actual results below were produced by compiling `src/458.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1JKJ&#x27;pz&#x27;{ol&#x27;{yhklthyr&#x27;vm&#x27;{ol&#x27;Jvu{yvs&#x27;Kh{h&#x27;Jvywvyh{pvu5<br>1PIT&#x27;pz&#x27;h&#x27;{yhklthyr&#x27;vm&#x27;{ol&#x27;Pu{lyuh{pvuhs&#x27;I&#124;zpulzz&#x27;Thjopul&#x27;Jvywvyh{pvu5<br>1KLJ&#x27;pz&#x27;{ol&#x27;{yhklthyr&#x27;vm&#x27;{ol&#x27;Kpnp{hs&#x27;Lx&#124;pwtlu{&#x27;Jvywvyh{pvu5</code> | <code>*CDC is the trademark of the Control Data Corporation.<br>*IBM is a trademark of the International Business Machine Corporation.<br>*DEC is the trademark of the Digital Equipment Corporation.</code> | <code>*CDC is the trademark of the Control Data Corporation.<br>*IBM is a trademark of the International Business Machine Corporation.<br>*DEC is the trademark of the Digital Equipment Corporation.</code> ✅ | Sample input |
| Boundary case | (empty line) | (empty line) | (empty line) ✅ | Empty line |
| Edge case | <code>&#x27;&#x27;&#x27;&#x27;</code> | <code>    </code> | <code>    </code> ✅ | Characters that decode to spaces |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Subtract 7 from every char |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Compare sample input and output character by character to find a simple encoding rule.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 458 / The Decoder | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
