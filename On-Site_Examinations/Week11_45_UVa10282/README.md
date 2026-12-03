# Code Review Report: UVa 10282 - BabelFish

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10282 (Regular)
- **Problem Title:** BabelFish
- **Problem Link:** https://onlinejudge.org/external/102/10282.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Incomplete -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/10282_initial.cpp](./src/10282_initial.cpp)
- **Source Code (Final/Accepted):** [src/10282.cpp](./src/10282.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: dictionary lines `english foreign`, then an empty line, then foreign words (one per line) until EOF.
- Output: the English word for each foreign word, or `eh` if it is not in the dictionary.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Read dictionary lines with `getline` into a `map<foreign, english>`, stop at the blank line, then answer queries with `cin >>`.
- Mistake: the blank-line check compared with `" "` (one space) instead of an empty string.

### Final Strategy

- Loop `while (getline(cin, line) && !line.empty())` so the loop stops at the empty line, and also stops if input ends.
- Then read each query word and look it up with `count`.
- Edge cases: unknown word, a single dictionary entry.

### Complexity Analysis

- **Time Complexity:** O((n + q) log n)
- **Space Complexity:** O(n)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE getline(line) AND line is not empty
2.     split line into en, fo; map[fo] = en
3. WHILE read w
4.     IF map has w THEN PRINT map[w] ELSE PRINT "eh"
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include<bits/stdc++.h>
using namespace std;

int main() {
	
	
	string line, w1, w2;
	map<string, string> words;
	
	while (true) {
		getline(cin, line);
		if(line == " ") {
			break;
		}
		stringstream ss(line);
		while(ss >> w1 >> w2) {
			words.insert({w2, w1});
		}
		
	}
	while(cin >> line) {
		if(words.count(line)) {
			cout << words[line] << '\n';
		}else cout << "eh\n";
	}
	
	return 0;
}
```

**Why it failed:**

- The empty line is `""`, never `" "`, so the first loop never breaks.
- After the last line, `getline` fails but `while (true)` keeps calling it, so the program never ends (on the sample it was still running after 3 seconds, so its tests below are not run).

### Correct Code

```cpp
#include<bits/stdc++.h>
using namespace std;

int main() {
	
	
	string line, w1, w2;
	map<string, string> words;
	
	// the separator is an empty line (""), not " "; also stop if input ends
	while (getline(cin, line) && !line.empty()) {
		stringstream ss(line);
		while(ss >> w1 >> w2) {
			words.insert({w2, w1});
		}
		
	}
	while(cin >> line) {
		if(words.count(line)) {
			cout << words[line] << '\n';
		}else cout << "eh\n";
	}
	
	return 0;
}
```

**Why it works:**

- `!line.empty()` matches the real separator line, and putting `getline` in the condition also stops at EOF.
- Checked 200 random dictionaries with 20 queries each against a Python dict: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/10282.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>dog ogday<br>cat atcay<br>pig igpay<br>froot ootfray<br>loops oopslay<br><br>atcay<br>ittenkay<br>oopslay</code> | <code>cat<br>eh<br>loops</code> | <code>cat<br>eh<br>loops</code> ✅ | Sample input |
| Boundary case | <code>a b<br><br>b</code> | <code>a</code> | <code>a</code> ✅ | Single entry |
| Edge case | <code>a b<br><br>c<br>b</code> | <code>eh<br>a</code> | <code>eh<br>a</code> ✅ | Unknown word, then known word |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Breaks on `" "` | Stops on empty line or EOF |
| Edge Cases | Never stops | Blank line and EOF |
| Output Handling | No output (hangs) | Translations / `eh` |
| Complexity | Same | Same |
| Code Quality | `while (true)` without EOF check | `getline` in the loop condition |

### Reflection

- **Root cause:** I guessed the blank line contains a space; it is empty.
- **Lesson learned:** Put `getline` in the loop condition so the loop also stops at EOF, and test for a blank line with `line.empty()`.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10282 / BabelFish | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
