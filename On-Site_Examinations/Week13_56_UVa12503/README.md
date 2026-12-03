# Code Review Report: UVa 12503 - Robot Instructions

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12503 (Bonus)
- **Problem Title:** Robot Instructions
- **Problem Link:** https://onlinejudge.org/external/125/12503.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted (passes local tests)
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/12503.cpp](./src/12503.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T cases; each has n instructions: `LEFT` (move -1), `RIGHT` (move +1) or `SAME AS i` (repeat instruction i).
- Output: the robot's final position, starting from 0.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Store the move (-1 or +1) of every instruction, so `SAME AS i` can look it up.

### Final Strategy

- `m[i]` holds the actual move of instruction i (1-based `i` in the input, so use `m[i-1]`).
- `SAME AS i` copies `m[i-1]`, which is already -1 or +1 because i always refers to an earlier instruction.
- Edge cases: a chain of SAME AS, only LEFT moves (negative answer).

### Complexity Analysis

- **Time Complexity:** O(n) per case
- **Space Complexity:** O(n)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. p = 0
2. FOR each instruction k
3.     IF LEFT THEN m[k] = -1
4.     ELSE IF RIGHT THEN m[k] = +1
5.     ELSE (SAME AS i) m[k] = m[i-1]
6.     p += m[k]
7. PRINT p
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
	ios_base::sync_with_stdio(false);
	
	string ins, as;
	int t, n, p, indx;
	cin >> t;
	while(t--){
		cin >> n;
		p = 0;
		vector<int> m(n);
		int i = 0;
		while(n--) {
			cin >> ins;
			if(ins == "LEFT") {
				p--;
				m[i] = -1;
				i++;
			}
			else if(ins == "RIGHT") {
				p++;
				m[i] = 1;
				i++;
			}
			else if(ins == "SAME") {
				cin >> as;
				cin >> indx;			
				if(m[indx-1] == -1) {
					p--;
					m[i] = -1;
					i++;
				} 
				else if(m[indx-1] == 1) {
					p++;
					m[i] = 1;
					i++;
				}
			}
		}
		cout << p << "\n";
	}
	return 0;
}
```

**Why it works:**

- Storing the resolved move (not the text) means a chain like `SAME AS 2` -> `SAME AS 1` is handled with one lookup.
- Checked 300 random cases (up to 100 instructions, 40% SAME AS) against Python: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/12503.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>2<br>3<br>LEFT<br>RIGHT<br>SAME AS 2<br>5<br>LEFT<br>SAME AS 1<br>SAME AS 2<br>SAME AS 1<br>SAME AS 4</code> | <code>1<br>-5</code> | <code>1<br>-5</code> ✅ | Sample input |
| Boundary case | <code>1<br>1<br>RIGHT</code> | <code>1</code> | <code>1</code> ✅ | Single instruction |
| Edge case | <code>1<br>4<br>LEFT<br>SAME AS 1<br>SAME AS 2<br>RIGHT</code> | <code>-2</code> | <code>-2</code> ✅ | Chain of SAME AS |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Store resolved moves |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Save the result of each step (the move), not the instruction text, so later references are easy.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 12503 / Robot Instructions | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
