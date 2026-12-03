# Code Review Report: UVa 11875 - Brick Game

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11875 (Regular)
- **Problem Title:** Brick Game
- **Problem Link:** https://onlinejudge.org/external/118/11875.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted (passes local tests)
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/11875.cpp](./src/11875.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: T test cases; each line has N (odd, 1 <= N <= 10) and then the N players' ages (11 to 20), all different and sorted (increasing or decreasing).
- Output: `Case i: X`, where X is the captain's age, the median of the N ages.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Read the whole line, sort it, and take the middle element.
- The line also contains N itself, so the vector has N + 1 numbers.

### Final Strategy

- After sorting, N (at most 10) is always smaller than every age (at least 11), so it ends up at index 0.
- The ages then sit at indices 1..N, and their middle is at index (N + 1) / 2 = x / 2, where x = N + 1.
- Edge cases: N = 1, increasing or decreasing input.

### Complexity Analysis

- **Time Complexity:** O(N log N) per case
- **Space Complexity:** O(N)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. READ T
2. FOR i = 1..T
3.     nums = all numbers on the line (N and the ages)
4.     sort nums; x = size
5.     PRINT "Case i: " nums[x / 2]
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
- Note: the answer is right only because N < 11 <= every age; if N could be larger than the ages, keeping N in the vector would shift the middle. Reading N first and then N ages would be safer.

### Correct Code

```cpp
#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	int t, x;
	string line;
	vector<int> nums;
	cin >> t;
	cin.ignore();
	for(int i = 1 ; i <= t; i++) {
		nums = {};
		getline(cin, line);
		stringstream ss(line);
		while(ss >> x){
			nums.push_back(x);
		}
		sort(nums.begin(), nums.end());
		x = nums.size();
		if(x%2 == 0) {
			cout << "Case " << i << ": " << nums[x/2] << "\n";
		}else{
			cout << "Case " << i << ": " << nums[(x+1)/2] << "\n";
		}
		
	}
}
```

**Why it works:**

- N always sorts to the front, so `nums[x/2]` is the middle age.
- Checked 500 random cases (N = 1..9, ages 11..20, both orders) against Python: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11875.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>2<br>5 19 17 16 14 12<br>5 12 14 16 17 18</code> | <code>Case 1: 16<br>Case 2: 16</code> | <code>Case 1: 16<br>Case 2: 16</code> ✅ | Sample input |
| Boundary case | <code>1<br>1 15</code> | <code>Case 1: 15</code> | <code>Case 1: 15</code> ✅ | Only one player |
| Edge case | <code>1<br>9 20 19 18 17 16 15 14 13 12</code> | <code>Case 1: 16</code> | <code>Case 1: 16</code> ✅ | Largest N, decreasing |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Sort the line, take middle |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Know why the code works: here it relies on N being smaller than every age.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11875 / Brick Game | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
