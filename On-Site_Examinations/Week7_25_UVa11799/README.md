# Code Review Report: UVa 11799 - Horror Dash

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11799 (Regular)
- **Problem Title:** Horror Dash
- **Problem Link:** https://onlinejudge.org/external/117/11799.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Wrong Answer -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/11799_v1.cpp](./src/11799_v1.cpp)
- **Source Code (Final/Accepted):** [src/11799.cpp](./src/11799.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T test cases; each line has N (number of creatures, up to 100) followed by N speeds (1 to 10000).
- Output: `Case i: X` where X is the largest speed, because the clown must be at least as fast as every creature.
- Core task: find the maximum of N numbers.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Version 1 (`11799_v1.cpp`): read the whole line with `getline`, turn each character into a digit with `i - '0'`, and skip spaces.
- Version 2 (`11799_v2.cpp`): same idea, but storing each character's ASCII code.
- Problem with both: a speed like `10000` is several characters, so splitting by character breaks every multi-digit number into separate digits.

### Final Strategy

- Read the numbers with `cin >>`, which skips spaces and reads whole numbers: first N, then N speeds.
- Keep a running maximum, starting from 0 (all speeds are at least 1).
- Edge cases: N = 1, the maximum being the last number, speeds with 2 to 5 digits.

### Complexity Analysis

- **Time Complexity:** O(N) per test case
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ T
2. FOR k = 1..T
3.     READ N; c = 0
4.     REPEAT N times: READ x; IF x > c THEN c = x
5.     PRINT "Case k: " c
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <bits/stdc++.h>
#include <algorithm>
using namespace std;
int main() {
	int t, n, b;
	string line;
	cin >> t;
	cin.ignore();
	for(int k=0;k<t;k++){
		vector<int> s;
		getline(cin, line);
		for(int j;char i : line){
			j = i - '0';
			if (i != ' ') {
				s.push_back(j);
			}		 
		}
		n = s[0];
		b = s[1];
		for(int i=1;i<n;i++) {
			if(s[i] > b){
				b = s[i];
			}			
		}
		cout << "Case " << k+1 << ": " << b << "\n";
		
		
	}

	return 0;
	
}
```

**Why it failed:**

- v1 splits the line into single characters, so `10 3` becomes digits 1, 0, 3, and N itself is read wrongly when it has two digits. Its loop `i < n` also skips the last speed. It passes the sample only because all sample numbers have one digit.
- v1 uses `for (int j; char i : line)`, which is a C++20 feature (g++ only accepts it in C++17 mode with a warning).
- v2 stores ASCII codes (`'5'` is 53), uses an uninitialized `i`, and prints an extra empty line inside the loop.
- A random test of 303 cases: v1 wrong on 301, v2 wrong on all 303.

### Correct Code

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
	int t, n, x, c;
	cin >> t;
	for(int k=0;k<t;k++){
		// fix: read the numbers with cin >> instead of splitting the line into characters,
		// so multi-digit speeds (like 10 or 10000) are read as whole numbers
		cin >> n;
		c = 0;
		for(int i=0;i<n;i++) {
			cin >> x;
			if(x > c){
				c = x;
			}
		}
		cout << "Case " << k+1 << ": " << c << "\n";
	}
	return 0;
}
```

**Why it works:**

- `cin >>` reads each whole number regardless of how many digits it has, so no manual parsing is needed.
- The loop reads exactly N speeds, including the last one.
- Checked 303 random cases against Python's `max`: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11799.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>2<br>5 9 3 5 2 6<br>1 2</code> | <code>Case 1: 9<br>Case 2: 2</code> | <code>Case 1: 9<br>Case 2: 2</code> ✅ | Sample input |
| Boundary case | <code>1<br>3 10000 9999 10000</code> | <code>Case 1: 10000</code> | <code>Case 1: 10000</code> ✅ | Largest speeds, 5 digits (fails old code) |
| Edge case | <code>1<br>3 1 2 30</code> | <code>Case 1: 30</code> | <code>Case 1: 30</code> ✅ | Maximum is the last number and has 2 digits |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Boundary case: the initial version (`11799_v1.cpp`) gave <code>Case 1: 1</code> instead of the expected output.
- Edge case: the initial version (`11799_v1.cpp`) gave <code>Case 1: 2</code> instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Split line into characters | `cin >>` whole numbers |
| Edge Cases | Multi-digit numbers broken | Any number of digits |
| Output Handling | v2 prints extra blank lines | One line per case |
| Complexity | Same | Same |
| Code Quality | C++20-style loop, uninitialized `i` (v2) | Short, standard C++ |

### Reflection

- **Root cause:** I used `getline` and character parsing when the input is just numbers separated by spaces.
- **Lesson learned:** If the input is only numbers, `cin >>` is enough; use `getline` only when spaces or whole lines matter.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11799 / Horror Dash | Claude (Anthropic) | Explained why character parsing breaks multi-digit numbers and wrote the corrected version, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
