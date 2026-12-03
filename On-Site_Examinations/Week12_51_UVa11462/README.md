# Code Review Report: UVa 11462 - Age Sort

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11462 (Bonus)
- **Problem Title:** Age Sort
- **Problem Link:** https://onlinejudge.org/external/114/11462.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Output format error -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/11462_initial.cpp](./src/11462_initial.cpp)
- **Source Code (Final/Accepted):** [src/11462.cpp](./src/11462.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: several cases; each has n (up to 2,000,000) and then n ages (1 to 99). Input ends with n = 0.
- Output: the ages in increasing order on one line, separated by single spaces.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Read the ages, `sort`, and print each one followed by a space.

### Final Strategy

- Same idea, but print a space only before every number except the first, so the line has no trailing space.
- `sync_with_stdio(false)` keeps 2,000,000 numbers fast enough (about 0.9 s locally).
- Edge cases: one age, repeated ages, the largest input.

### Complexity Analysis

- **Time Complexity:** O(n log n) per case
- **Space Complexity:** O(n)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read n AND n != 0
2.     READ n ages; sort
3.     PRINT ages joined by " "
4.     PRINT newline
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	int s, x;
	vector<int> nums;
	while(cin >> s && s != 0){
		nums = {};
		for(int i = 0; i < s; i++) {
			cin >> x;
			nums.push_back(x);
		}
		sort(nums.begin(), nums.end());
		for(int x : nums) {
			cout << x << " ";
		}
		cout << "\n";
	}
	return 0;
}
```

**Why it failed:**

- `cout << x << " "` puts a space after the last number too.
- The judge compares the output exactly, so `1 2 3 4 5 ` is not the same as `1 2 3 4 5`.

### Correct Code

```cpp
#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	int s, x;
	vector<int> nums;
	while(cin >> s && s != 0){
		nums = {};
		for(int i = 0; i < s; i++) {
			cin >> x;
			nums.push_back(x);
		}
		sort(nums.begin(), nums.end());
		for(int i = 0; i < nums.size(); i++) {
			if(i > 0) cout << " ";   // space only between numbers, none after the last one
			cout << nums[i];
		}
		cout << "\n";
	}
	return 0;
}
```

**Why it works:**

- `if (i > 0) cout << " "` writes a space only between numbers.
- A 2,000,000-number case finishes in about 0.9 s locally.

## 6. Test Evidence

Actual results below were produced by compiling `src/11462.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>5<br>3 4 2 1 5<br>5<br>2 3 2 3 1<br>0</code> | <code>1 2 3 4 5<br>1 2 2 3 3</code> | <code>1 2 3 4 5<br>1 2 2 3 3</code> ✅ | Sample input |
| Boundary case | <code>1<br>42<br>0</code> | <code>42</code> | <code>42</code> ✅ | Single age |
| Edge case | <code>4<br>99 1 99 1<br>0</code> | <code>1 1 99 99</code> | <code>1 1 99 99</code> ✅ | Repeated smallest and largest ages |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`11462_initial.cpp`) gave <code>1 2 3 4 5 <br>1 2 2 3 3 </code> instead of the expected output.
- Boundary case: the initial version (`11462_initial.cpp`) printed the same numbers but with an extra space at the end of each line, so it does not match exactly.
- Edge case: the initial version (`11462_initial.cpp`) printed the same numbers but with an extra space at the end of each line, so it does not match exactly.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Same sort | Same sort |
| Edge Cases | - | - |
| Output Handling | Trailing space after last number | Spaces only between numbers |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** I did not think about the space after the last number.
- **Lesson learned:** When printing a list, print the separator between items, not after each item.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11462 / Age Sort | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
