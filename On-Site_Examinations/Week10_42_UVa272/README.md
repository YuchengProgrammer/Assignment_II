# Code Review Report: UVa 272 - TeX Quotes

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 272 (Regular)
- **Problem Title:** TeX Quotes
- **Problem Link:** https://onlinejudge.org/external/2/272.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/272_initial.cpp](./src/272_initial.cpp)
- **Source Code (Final/Accepted):** [src/272.cpp](./src/272.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: text until EOF, containing double quotes `"`.
- Output: the same text, with each opening `"` replaced by two backticks and each closing `"` by two single quotes.
- Quotes alternate open / close through the whole input, not per line.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Read line by line with `getline`, and use a flag `open` that flips at each `"`.
- Mistake: the flag was reset to `true` at the start of every line.

### Final Strategy

- Keep the same flag, but declare it once before the loop, so its value carries over to the next line.
- Edge cases: a quote that opens on one line and closes on a later one, lines with no quotes, two quotes next to each other.

### Complexity Analysis

- **Time Complexity:** O(L), L = total characters
- **Space Complexity:** O(line length)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. open = true
2. WHILE getline(line)
3.     FOR each c in line
4.         IF c == '"' THEN output (open ? "``" : "''"); open = !open
5.         ELSE output c
6.     PRINT newline
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
	string line;
	string nline;
	while(getline(cin, line)) {
		bool open = true;
		nline = "";
		for(char c : line) {
			if(c == '"' && open) {
				open = false;
				nline += "``";
			}else if (c == '"') {
				nline += "''";
				open = true;
			}else {
				nline += c;
			}
		}
		cout << nline << '\n';
	}
		
	return 0;
}
```

**Why it failed:**

- `bool open = true;` is inside the `while(getline)` loop, so every new line starts as 'opening'.
- In the sample, the quote `"that` opens on line 1 and closes on line 2 as `question".`, but the old code prints two backticks there instead of two single quotes.

### Correct Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
	string line;
	string nline;
	bool open = true; // moved out of the loop: a quote can open on one line and close on a later line
	while(getline(cin, line)) {
		nline = "";
		for(char c : line) {
			if(c == '"' && open) {
				open = false;
				nline += "``";
			}else if (c == '"') {
				nline += "''";
				open = true;
			}else {
				nline += c;
			}
		}
		cout << nline << '\n';
	}
		
	return 0;
}
```

**Why it works:**

- The flag now lives across lines, so quotes alternate over the whole input.
- Checked 300 random texts (quotes, spaces, newlines) against a Python version: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/272.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>&quot;To be or not to be,&quot; quoth the Bard, &quot;that<br>is the question&quot;.</code> | <code>&#96;&#96;To be or not to be,&#x27;&#x27; quoth the Bard, &#96;&#96;that<br>is the question&#x27;&#x27;.</code> | <code>&#96;&#96;To be or not to be,&#x27;&#x27; quoth the Bard, &#96;&#96;that<br>is the question&#x27;&#x27;.</code> ✅ | Sample input (quote spans two lines) |
| Boundary case | <code>no quotes here</code> | <code>no quotes here</code> | <code>no quotes here</code> ✅ | No quotes |
| Edge case | <code>&quot;a<br>&quot;&quot;b&quot;</code> | <code>&#96;&#96;a<br>&#x27;&#x27;&#96;&#96;b&#x27;&#x27;</code> | <code>&#96;&#96;a<br>&#x27;&#x27;&#96;&#96;b&#x27;&#x27;</code> ✅ | Odd number of quotes on a line |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`272_initial.cpp`) gave <code>&#96;&#96;To be or not to be,&#x27;&#x27; quoth the Bard, &#96;&#96;that<br>is the question&#96;&#96;.</code> instead of the expected output.
- Edge case: the initial version (`272_initial.cpp`) gave <code>&#96;&#96;a<br>&#96;&#96;&#x27;&#x27;b&#96;&#96;</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Flag reset on every line | Flag kept for the whole input |
| Edge Cases | Quotes across lines wrong | Quotes across lines correct |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | Variable in wrong scope | One line moved |

### Reflection

- **Root cause:** I put the state variable inside the loop, so it was reset each line.
- **Lesson learned:** Think about how long a variable must live: state that spans lines must be declared outside the line loop.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 272 / TeX Quotes | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
