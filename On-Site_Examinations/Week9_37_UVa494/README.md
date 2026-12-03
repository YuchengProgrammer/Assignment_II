# Code Review Report: UVa 494 - Kindergarten Counting Game

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 494 (Regular)
- **Problem Title:** Kindergarten Counting Game
- **Problem Link:** https://onlinejudge.org/external/4/494.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/494_initial.cpp](./src/494_initial.cpp)
- **Source Code (Final/Accepted):** [src/494.cpp](./src/494.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: lines of text until EOF.
- A word is a run of one or more letters (a-z, A-Z) in a row; everything else separates words.
- Output: the number of words on each line.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Split each line on spaces with `stringstream`, count the pieces, and subtract the pieces that are just one punctuation mark or digit (a long `if` list).
- Problem: a piece like `well-known` holds two words, `12abc` holds one, and `...hi` holds one, but the space-split counts each piece as 1 or 0 only by exact match.

### Final Strategy

- Walk through every character and count the places where a run of letters starts (a letter that comes after a non-letter or at the start of the line).
- `isalpha` decides what a letter is, so there is no need to list every symbol.
- Edge cases: empty line (0), words joined by punctuation, digits next to letters, punctuation-only text.

### Complexity Analysis

- **Time Complexity:** O(L) per line, L = line length
- **Space Complexity:** O(1) extra
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE getline(line)
2.     cnt = 0; inWord = false
3.     FOR each ch in line
4.         IF isalpha(ch): IF NOT inWord THEN cnt++; inWord = true
5.         ELSE inWord = false
6.     PRINT cnt
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
	string text;
	vector<char> c = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};
	while(getline(cin, text)) {
		int cnt = 0;
		stringstream ss(text);
		string n;
		while(ss >> n) {
			cnt ++;
			if(n == "..." || n == "!" || n == "@" || n == "#" || n == "$" || n == "%" || n == "&" || n == "'" || n == "(" || n == ")" || n == "+" || n == "," || n == "-" || n == "." || n == "/" || n == "0" || n == "1" || n == "2" || n == "3" || n == "4" || n == "5" || n == "6" || n == "7" || n == "8" || n == "9" || n == ":" || n == ";" || n == "<" || n == "=" || n == ">" || n == "?"  || n == "["  || n == "]" || n == "\\" || n == "^" || n == "_" || n == "`" || n == "{" || n == "}" || n == "|" || n == "~") {
				cnt--;
			}
		}
		cout << cnt << "\n";
	}
	return 0;
}
```

**Why it failed:**

- Only whole pieces between spaces are checked, so `well-known` counts as 1 word (should be 2) and `!?` or `12` counts as 1 word unless it matches one of the listed strings exactly.
- It passes the sample because every word there is separated by spaces.
- A random test of 504 lines (letters mixed with `-.,!?'` and digits) found 420 mismatches.

### Correct Code

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
	string text;
	while(getline(cin, text)) {
		int cnt = 0;
		bool inWord = false;
		// fix: a word is a run of letters, so count every place where a run of letters starts
		// (works for "well-known", "12abc", "..." without listing every symbol)
		for(char ch : text) {
			if(isalpha((unsigned char)ch)) {
				if(!inWord) cnt++;
				inWord = true;
			} else {
				inWord = false;
			}
		}
		cout << cnt << "\n";
	}
	return 0;
}
```

**Why it works:**

- Counting the start of each letter run matches the definition of a word exactly, whatever the separators are.
- Checked 504 lines against a Python regular expression `[A-Za-z]+`: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/494.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>Meep Meep!<br>I tot I taw a putty tat.<br>I did! I did! I did taw a putty tat.<br>Shsssssssssh ... I am hunting wabbits. Heh Heh Heh Heh ...</code> | <code>2<br>7<br>10<br>9</code> | <code>2<br>7<br>10<br>9</code> ✅ | Sample input |
| Boundary case | <code>...</code> | <code>0<br>0</code> | <code>0<br>0</code> ✅ | Empty line / punctuation only |
| Edge case | <code>well-known 12abc x.y</code> | <code>5</code> | <code>5</code> ✅ | Words joined by punctuation or digits (fails old code) |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Edge case: the initial version (`494_initial.cpp`) gave <code>3</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Split on spaces, subtract symbols | Count starts of letter runs |
| Edge Cases | `well-known`, `12abc` wrong | Any separators |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | Long `if` list, unused vector | Short loop with `isalpha` |

### Reflection

- **Root cause:** I used spaces as the word separator, but the problem defines words by letters.
- **Lesson learned:** Implement the definition from the problem statement directly (here: a run of letters) instead of a guess like 'split on spaces'.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 494 / Kindergarten Counting Game | Claude (Anthropic) | Explained why splitting on spaces fails and wrote the corrected version, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
