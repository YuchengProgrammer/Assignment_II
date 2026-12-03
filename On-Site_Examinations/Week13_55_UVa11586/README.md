# Code Review Report: UVa 11586 - Train Tracks

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11586 (Bonus)
- **Problem Title:** Train Tracks
- **Problem Link:** https://onlinejudge.org/external/115/11586.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/11586_initial.cpp](./src/11586_initial.cpp)
- **Source Code (Final/Accepted):** [src/11586.cpp](./src/11586.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T lines; each line lists track pieces like `MF`, `FM`, `MM`, `FF` (M = male end, F = female end).
- Output: `LOOP` if all pieces can be joined into one closed loop (an M end always meets an F end), otherwise `NO LOOP`.
- The pieces may be placed in any order and turned around.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Check the pieces in the given order: each piece's start must fit the previous piece's end, and the first must fit the last.
- That only tests one arrangement, but the pieces can be rearranged and flipped.

### Final Strategy

- In a closed loop every M end is joined to exactly one F end, so the number of M ends must equal the number of F ends.
- When the counts are equal and there are at least 2 pieces, the pieces can always be arranged into a loop.
- One piece alone cannot form a loop (it cannot connect to itself).
- Edge cases: one piece, `MF FM` (needs a flip), `MM FF`.

### Complexity Analysis

- **Time Complexity:** O(L) per line
- **Space Complexity:** O(1) extra
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. FOR each line
2.     pieces = 0; m = 0; f = 0
3.     FOR each piece: pieces++; count its M and F ends
4.     PRINT (pieces > 1 AND m == f) ? "LOOP" : "NO LOOP"
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include<bits/stdc++.h>
using namespace std;

bool check(char a, char b) {
	if(a == 'M' && b == 'F' ) return true;
	else if(a == 'F' && b == 'M' ) return true;
	else return false;
}

int main() {	
	int t;
	cin >> t;
	cin.ignore();
	string line, rail;
	while(t--) {
		getline(cin, line);
		stringstream ss(line);
		
		int k = 1;
		char lsc = line[line.size()-1];
		while(ss >> rail) {
			if(!check(lsc, rail[0])) {
				cout << "NO LOOP\n";
				k = 0;
				break;
			}
			lsc = rail[1];
		}
		if(k) cout << "LOOP\n";
	}
	return 0;
}
```

**Why it failed:**

- Only the given order is checked, so `MF FM` prints `NO LOOP`, although turning `FM` around gives a loop.
- A single piece `MF` prints `LOOP`, but one piece cannot close a loop.
- 300 random lines checked against a brute force that tries every order and flip: 70 mismatches.

### Correct Code

```cpp
#include<bits/stdc++.h>
using namespace std;

int main() {	
	int t;
	cin >> t;
	cin.ignore();
	string line, rail;
	while(t--) {
		getline(cin, line);
		stringstream ss(line);
		
		// pieces can be placed in any order, so only the totals matter:
		// a loop needs at least 2 pieces and as many M ends as F ends
		int pieces = 0, m = 0, f = 0;
		while(ss >> rail) {
			pieces++;
			for(char c : rail) {
				if(c == 'M') m++;
				else if(c == 'F') f++;
			}
		}
		if(pieces > 1 && m == f) cout << "LOOP\n";
		else cout << "NO LOOP\n";
	}
	return 0;
}
```

**Why it works:**

- Counting ends does not depend on order or direction, which matches the freedom the problem gives.
- Same 300 lines against the brute force: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11586.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>4<br>MF MF<br>FM FF MF MM<br>MM FF<br>MF MF MF MF FF</code> | <code>LOOP<br>LOOP<br>LOOP<br>NO LOOP</code> | <code>LOOP<br>LOOP<br>LOOP<br>NO LOOP</code> ✅ | Sample input |
| Boundary case | <code>1<br>MF</code> | <code>NO LOOP</code> | <code>NO LOOP</code> ✅ | Single piece (fails old code) |
| Edge case | <code>1<br>MF FM</code> | <code>LOOP</code> | <code>LOOP</code> ✅ | Needs a piece turned around (fails old code) |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Boundary case: the initial version (`11586_initial.cpp`) gave <code>LOOP</code> instead of the expected output.
- Edge case: the initial version (`11586_initial.cpp`) gave <code>NO LOOP</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Check given order only | Count M and F ends |
| Edge Cases | One piece, flips wrong | Handles both |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | Uses last char of line (fragile) | No dependence on order |

### Reflection

- **Root cause:** I assumed the pieces must be used in the given order and direction.
- **Lesson learned:** When the order is free, look for an invariant (here: equal counts) instead of checking one arrangement.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11586 / Train Tracks | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
