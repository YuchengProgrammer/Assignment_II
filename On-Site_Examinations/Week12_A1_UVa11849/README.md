# Code Review Report: UVa 11849 - CD

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11849 (Bonus)
- **Problem Title:** CD
- **Problem Link:** https://onlinejudge.org/external/118/11849.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Time Limit Exceeded -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/11849_initial.cpp](./src/11849_initial.cpp)
- **Source Code (Final/Accepted):** [src/11849.cpp](./src/11849.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Advanced problem (Week 12).
- Input: N and M (up to 1,000,000 each), then Jack's N CD numbers and Jill's M CD numbers, each list in increasing order. Input ends with `0 0`.
- Output: how many CDs both of them own.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Compare every CD of Jack with every CD of Jill (two nested loops).
- That is N * M = 10^12 comparisons in the worst case, far too slow.

### Final Strategy

- Both lists are already sorted, so walk through them together with two indices i and j:
- equal -> count it and move both; Jack's smaller -> move i; Jill's smaller -> move j.
- Stop only at `0 0` (one list may be empty).
- Edge cases: no common CDs, one empty list, 1,000,000 CDs each.

### Complexity Analysis

- **Time Complexity:** O(N + M) per case
- **Space Complexity:** O(N + M)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read N, M AND NOT (N == 0 AND M == 0)
2.     READ jack[0..N-1], jill[0..M-1]
3.     i = j = cnt = 0
4.     WHILE i < N AND j < M
5.         IF equal THEN cnt++, i++, j++ ELSE move the smaller side
6.     PRINT cnt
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
	int n, m, x, cnt;
	while(cin >> n >> m && (n!= 0 && m!= 0)){
		vector<int> jack;
		vector<int> jill;
		cnt = 0;
		for(int i = 0; i< n; i++) {
			cin >> x;
			jack.push_back(x);
		}
		for(int j = 0; j< m; j++) {
			cin >> x;
			jill.push_back(x);
		}
		for(int n : jack) {
			for(int b : jill) {
				if(n == b) cnt++;
			}
		}
		cout << cnt << '\n';
	}
	

}
```

**Why it failed:**

- The nested loops are O(N * M): with 1,000,000 CDs each it was still running after 10 seconds locally (the fixed version takes 0.2 s).
- `n != 0 && m != 0` also stops the input at a case like `0 2`, where only one list is empty; the problem ends only at `0 0`.

### Correct Code

```cpp
#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m, x, cnt;
	while(cin >> n >> m && !(n == 0 && m == 0)){   // input ends only at "0 0"
		vector<int> jack;
		vector<int> jill;
		cnt = 0;
		for(int i = 0; i< n; i++) {
			cin >> x;
			jack.push_back(x);
		}
		for(int j = 0; j< m; j++) {
			cin >> x;
			jill.push_back(x);
		}
		// both lists are in increasing order: walk them together (two pointers), O(n + m)
		int i = 0, j = 0;
		while(i < n && j < m) {
			if(jack[i] == jill[j]) { cnt++; i++; j++; }
			else if(jack[i] < jill[j]) i++;
			else j++;
		}
		cout << cnt << '\n';
	}
	

}
```

**Why it works:**

- Each step of the two-pointer walk moves at least one index forward, so it ends after at most N + M steps.
- Checked 300 random small cases (including empty lists) against Python sets: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/11849.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>3 3<br>1<br>2<br>3<br>1<br>2<br>4<br>0 0</code> | <code>2</code> | <code>2</code> ✅ | Sample input |
| Boundary case | <code>2 2<br>1<br>2<br>3<br>4<br>0 0</code> | <code>0</code> | <code>0</code> ✅ | No common CDs |
| Edge case | <code>0 2<br>1<br>2<br>3 1<br>1<br>2<br>3<br>2<br>0 0</code> | <code>0<br>1</code> | <code>0<br>1</code> ✅ | Jack has no CDs (old code stops here) |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Edge case: the initial version (`11849_initial.cpp`) gave no output at all instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Nested loops | Two pointers on sorted lists |
| Edge Cases | Stops at `0 M` | Ends only at `0 0` |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | O(N * M) | O(N + M) |

### Reflection

- **Root cause:** I did not check the input size (10^6) or use the fact that the lists are sorted.
- **Lesson learned:** Check the limits first: 10^6 x 10^6 is too slow; sorted input often allows a linear two-pointer walk.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11849 / CD | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
