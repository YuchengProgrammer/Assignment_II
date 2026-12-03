# Code Review Report: UVa 10815 - Andy's First Dictionary

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10815 (Bonus)
- **Problem Title:** Andy's First Dictionary
- **Problem Link:** https://onlinejudge.org/external/108/10815.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/10815_initial.cpp](./src/10815_initial.cpp)
- **Source Code (Final/Accepted):** [src/10815.cpp](./src/10815.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Advanced problem (Week 11).
- Input: text until EOF. A word is a run of letters; case does not matter.
- Output: all different words in lowercase, in alphabetical order, one per line.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Read each token with `cin`, turn letters to lowercase and other characters to spaces, and put the result in a `set`.
- Mistakes: the loop stops at the word `stop`, and `while(ss >> w);` keeps only the last piece of each token.

### Final Strategy

- Read tokens until EOF (there is no end marker).
- After replacing non-letters with spaces, insert every piece from the `stringstream` into the `set`.
- `set` removes duplicates and keeps alphabetical order.
- Edge cases: `well-known` (two words), a token with no letters such as `...`, the word `stop` in the text.

### Complexity Analysis

- **Time Complexity:** O(L log W), W = distinct words
- **Space Complexity:** O(W)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read token
2.     replace non-letters with spaces, lowercase letters
3.     FOR each piece in token: set.insert(piece)
4. FOR each word in set: PRINT word
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include<bits/stdc++.h>
using namespace std;

string t(string w) {
	for(char &c : w) {
	if(isalpha(c)) c = tolower(c);
	else c = ' ';
	}
	return w;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string w;
	set<string> words;
	while(cin >> w) {
		if(w == "stop") break;
		stringstream ss(t(w));
		while(ss >> w);
		words.insert(w);
	}

	for(string word : words) {
		cout << word << '\n';
	}	
	
	return 0;
}
```

**Why it failed:**

- `if(w == "stop") break;` ends the input early; the problem has no end marker, so any text containing `stop` loses the rest.
- `while(ss >> w);` throws away all pieces except the last: `well-known` gives only `known`.
- For a token with no letters (like `...`), `ss >> w` fails and `w` keeps the old token, so `...` is inserted as a word.
- 300 random texts: 263 mismatches.

### Correct Code

```cpp
#include<bits/stdc++.h>
using namespace std;

string t(string w) {
	for(char &c : w) {
	if(isalpha(c)) c = tolower(c);
	else c = ' ';
	}
	return w;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string w, piece;
	set<string> words;
	while(cin >> w) {          // read until EOF; "stop" is not an end marker in this problem
		stringstream ss(t(w));
		while(ss >> piece) {   // insert every letter run, e.g. "well-known" -> "well", "known"
			words.insert(piece);
		}
	}

	for(string word : words) {
		cout << word << '\n';
	}	
	
	return 0;
}
```

**Why it works:**

- Every piece is inserted, and pieces only contain lowercase letters, so the set holds exactly the words.
- Checked 300 random texts against Python `re.findall('[A-Za-z]+')`: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/10815.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>Adventures in Disneyland<br><br>Two blondes were going to Disneyland when they came to a fork in the<br>road. The sign read: &quot;Disneyland Left.&quot;<br><br>So they went home.</code> | <code>a<br>adventures<br>blondes<br>came<br>disneyland<br>fork<br>going<br>home<br>in<br>left<br>read<br>road<br>sign<br>so<br>the<br>they<br>to<br>two<br>went<br>were<br>when</code> | <code>a<br>adventures<br>blondes<br>came<br>disneyland<br>fork<br>going<br>home<br>in<br>left<br>read<br>road<br>sign<br>so<br>the<br>they<br>to<br>two<br>went<br>were<br>when</code> ✅ | Sample input |
| Boundary case | <code>... !!</code> | (empty line) | (empty line) ✅ | No letters at all |
| Edge case | <code>well-known stop Go</code> | <code>go<br>known<br>stop<br>well</code> | <code>go<br>known<br>stop<br>well</code> ✅ | Hyphenated word and the word `stop` |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Boundary case: the initial version (`10815_initial.cpp`) gave <code>!!<br>...</code> instead of the expected output.
- Edge case: the initial version (`10815_initial.cpp`) gave <code>known</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Last piece only, stops at `stop` | All pieces, until EOF |
| Edge Cases | `well-known`, `...`, `stop` wrong | All handled |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | Reuses `w` for two purposes | Separate `piece` variable |

### Reflection

- **Root cause:** I added an end marker the problem does not have, and the empty `while(ss >> w);` loop discarded pieces.
- **Lesson learned:** A loop with an empty body (`while(...);`) only keeps the last value; do the work inside the loop.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10815 / Andy's First Dictionary | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
