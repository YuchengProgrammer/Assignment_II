# Code Review Report: UVa 12250 - Language Detection

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12250 (Regular)
- **Problem Title:** Language Detection
- **Problem Link:** https://onlinejudge.org/external/122/12250.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted (passes local tests)
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/12250.cpp](./src/12250.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: one word per line (up to 2000 cases), ending with `#`.
- Output: `Case i: LANGUAGE` for HELLO/HOLA/HALLO/BONJOUR/CIAO/ZDRAVSTVUJTE, otherwise `Case i: UNKNOWN`.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Compare the word with the six greetings using an `if / else if` chain.

### Final Strategy

- Read words until `#`, count the cases, and print the matching language.
- The final `else` handles every other word.
- Edge cases: an unknown word, a lowercase greeting (it does not match, so UNKNOWN).

### Complexity Analysis

- **Time Complexity:** O(1) per word
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. t = 0
2. WHILE read s AND s != "#"
3.     t++
4.     PRINT "Case t: " + language of s, or UNKNOWN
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
#include<bits/stdc++.h>
using namespace std;

int main() {
	string s;
	int t = 0;
	while(cin >> s && s != "#") {
		t++;
		if(s == "HELLO") cout << "Case " << t << ": ENGLISH\n";
		else if (s == "HOLA")  cout << "Case " << t << ": SPANISH\n";
		else if(s == "HALLO") cout << "Case " << t << ": GERMAN\n";
		else if(s == "BONJOUR") cout << "Case " << t << ": FRENCH\n";
		else if(s == "CIAO") cout << "Case " << t << ": ITALIAN\n";
		else if(s == "ZDRAVSTVUJTE") 	cout << "Case " << t << ": RUSSIAN\n";
		else cout << "Case " << t << ": UNKNOWN\n";	
	}
	return 0;
}
```

**Why it works:**

- Exact string comparison matches the six greetings, and the case counter increases once per word.

## 6. Test Evidence

Actual results below were produced by compiling `src/12250.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>HELLO<br>HOLA<br>HALLO<br>BONJOUR<br>CIAO<br>ZDRAVSTVUJTE<br>#</code> | <code>Case 1: ENGLISH<br>Case 2: SPANISH<br>Case 3: GERMAN<br>Case 4: FRENCH<br>Case 5: ITALIAN<br>Case 6: RUSSIAN</code> | <code>Case 1: ENGLISH<br>Case 2: SPANISH<br>Case 3: GERMAN<br>Case 4: FRENCH<br>Case 5: ITALIAN<br>Case 6: RUSSIAN</code> ✅ | Sample input |
| Boundary case | <code>#</code> | (empty line) | (empty line) ✅ | No cases |
| Edge case | <code>hello<br>HI<br>#</code> | <code>Case 1: UNKNOWN<br>Case 2: UNKNOWN</code> | <code>Case 1: UNKNOWN<br>Case 2: UNKNOWN</code> ✅ | Lowercase greeting and unknown word |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | if / else if chain |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** A simple lookup can be an `if` chain; a `map<string,string>` would also work.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 12250 / Language Detection | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
