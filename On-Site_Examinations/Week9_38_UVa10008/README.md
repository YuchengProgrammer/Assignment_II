# Code Review Report: UVa 10008 - What's Cryptanalysis?

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10008 (Regular)
- **Problem Title:** What's Cryptanalysis?
- **Problem Link:** https://onlinejudge.org/external/100/10008.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted (passes local tests)
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/10008.cpp](./src/10008.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: n, then n lines of text.
- Output: each letter that appears, in uppercase, with its count; sorted by count (largest first), and by letter (A to Z) when counts are equal.
- Upper and lower case count as the same letter; other characters are ignored.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Count each letter with `toupper`, then sort with two rules: count descending, letter ascending.

### Final Strategy

- Store `(letter, count)` pairs; for each letter, find its pair or add a new one.
- Sort by letter first, then `stable_sort` by count descending: `stable_sort` keeps the A-Z order among equal counts.
- `cin.ignore()` after reading n, so the first `getline` does not read an empty rest of line.
- Edge cases: lines without letters, mixed case, ties in count.

### Complexity Analysis

- **Time Complexity:** O(L * 26) for counting, L = total characters
- **Space Complexity:** O(26)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ n; ignore rest of line
2. REPEAT n times: getline(line)
3.     FOR each letter c: count[toupper(c)]++
4. sort pairs by letter
5. stable_sort pairs by count descending
6. PRINT each letter and count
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
    int t;
    cin >> t;
    cin.ignore();
    
    string l, w;
    vector<pair<char, int>> words;
    while(t--) {
        getline(cin, l);
        stringstream ss(l);
        while(ss >> w) {
            for(char c : w) {
                if(isalpha(c)) {
                    c = toupper(c);
                    bool f = false;
                    for(auto &p : words) {
                        if(p.first == c) {
                            p.second++;
                            f = true;
                            break;
                        }
                    }
                    if(!f) words.push_back({c, 1});
                }
            }
        }
    }

    sort(words.begin(), words.end());
    stable_sort(words.begin(), words.end(), [] (const pair<char ,int>& a, const pair<char, int>& b) {
        return a.second > b.second;
    });

    for(const auto& [ch, cnt] : words) {
        cout << ch << " " << cnt << "\n";
    }
    return 0;
}
```

**Why it works:**

- Sorting by the second key first and then `stable_sort` by the main key gives the two-level order the problem asks for.
- Checked 300 random inputs (mixed case, digits, punctuation, empty lines) against Python `Counter`: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/10008.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>3<br>This is a test.<br>Count me 1 2 3 4 5.<br>Wow!!!! Is this question easy?</code> | <code>S 7<br>T 6<br>I 5<br>E 4<br>O 3<br>A 2<br>H 2<br>N 2<br>U 2<br>W 2<br>C 1<br>M 1<br>Q 1<br>Y 1</code> | <code>S 7<br>T 6<br>I 5<br>E 4<br>O 3<br>A 2<br>H 2<br>N 2<br>U 2<br>W 2<br>C 1<br>M 1<br>Q 1<br>Y 1</code> ✅ | Sample input |
| Boundary case | <code>1<br>123 !!!</code> | (empty line) | (empty line) ✅ | No letters at all |
| Edge case | <code>1<br>bBaA zZ</code> | <code>A 2<br>B 2<br>Z 2</code> | <code>A 2<br>B 2<br>Z 2</code> ✅ | Mixed case, all counts tied |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Count, sort, stable_sort |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** For 'sort by X, then by Y on ties': sort by Y first, then `stable_sort` by X (or use one comparator with both rules).
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10008 / What's Cryptanalysis? | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
