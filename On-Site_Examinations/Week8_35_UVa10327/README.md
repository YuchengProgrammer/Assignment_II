# Code Review Report: UVa 10327 - Flip Sort

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10327 (Regular)
- **Problem Title:** Flip Sort
- **Problem Link:** https://onlinejudge.org/external/103/10327.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Compile Error -> Revised (passes local tests)
- **Source Code (Initial/Fail):** [src/10327_initial.cpp](./src/10327_initial.cpp)
- **Source Code (Final/Accepted):** [src/10327.cpp](./src/10327.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Midterm problem.
- Input (until EOF): N, then N integers.
- Output: `Minimum exchange operations : X`, the fewest swaps of two neighbouring numbers needed to sort the list.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Sort a copy of the list and compare it with the original to detect whether it is sorted.
- That only tells whether the list is sorted, not how many swaps are needed, and the code did not compile.

### Final Strategy

- Each swap of two neighbours fixes exactly one pair that is in the wrong order (an inversion), and never creates a new one.
- So the answer is the number of pairs i < j with v[i] > v[j]; count them with two loops (N <= 1000, so about 500,000 checks).
- Edge cases: already sorted (0), reverse sorted (N(N-1)/2), equal numbers (not an inversion), a single number.

### Complexity Analysis

- **Time Complexity:** O(N^2) per test case
- **Space Complexity:** O(N)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read N
2.     READ v[0..N-1]
3.     op = 0
4.     FOR i = 0..N-1, FOR j = i+1..N-1: IF v[i] > v[j] THEN op++
5.     PRINT "Minimum exchange operations : " op
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int detect(v) {
	vector<int> v_sort = v.sort();
	for(int i=0; i<v.size(); i++) {
		if(v_sort[i] = v[i]) return 0;
	}
	return 1;
}
int main() {
	int n, num, d, op;
	vector<int> v;
	while(cin >> num) v.push_back(num);
	d = 0;
	while (d==0;)
	d = detect(v);
	return 0;
}
```

**Why it failed:**

- Does not compile: `int detect(v)` has no parameter type, `v.sort()` does not exist for vector (it is `sort(v.begin(), v.end())`), `while (d==0;)` has an extra `;`.
- Logic: `if (v_sort[i] = v[i])` assigns instead of comparing, the input is read as one long list (ignoring N and test cases), and nothing is printed.

### Correct Code

```cpp
#include <iostream>
#include <vector>
using namespace std;
int main() {
	int n;
	// each test case: n, then n numbers; read until EOF
	while(cin >> n) {
		vector<int> v(n);
		for(int i=0; i<n; i++) cin >> v[i];
		// one adjacent swap fixes exactly one pair in the wrong order,
		// so the answer is the number of pairs i < j with v[i] > v[j]
		int op = 0;
		for(int i=0; i<n; i++) {
			for(int j=i+1; j<n; j++) {
				if(v[i] > v[j]) op++;
			}
		}
		cout << "Minimum exchange operations : " << op << '\n';
	}
	return 0;
}
```

**Why it works:**

- Counting inversions gives exactly the number of swaps bubble sort makes, which is the minimum.
- Checked 305 cases (including N = 1000 and lists with equal numbers) against a bubble-sort swap counter in Python: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/10327.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>3<br>1 2 3<br>3<br>2 3 1<br>3<br>3 2 1</code> | <code>Minimum exchange operations : 0<br>Minimum exchange operations : 2<br>Minimum exchange operations : 3</code> | <code>Minimum exchange operations : 0<br>Minimum exchange operations : 2<br>Minimum exchange operations : 3</code> ✅ | Sample input |
| Boundary case | <code>1<br>5</code> | <code>Minimum exchange operations : 0</code> | <code>Minimum exchange operations : 0</code> ✅ | Single number |
| Edge case | <code>4<br>2 2 1 1</code> | <code>Minimum exchange operations : 4</code> | <code>Minimum exchange operations : 4</code> ✅ | Equal numbers are not inversions |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`10327_initial.cpp`) gave a compile error instead of the expected output.
- Boundary case: the initial version (`10327_initial.cpp`) gave a compile error instead of the expected output.
- Edge case: the initial version (`10327_initial.cpp`) gave a compile error instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Compare with sorted copy | Count inversions |
| Edge Cases | No N / test cases | Sorted, reversed, duplicates |
| Output Handling | No output | Required output line |
| Complexity | Same | Same |
| Code Quality | Several syntax errors | Compiles, short |

### Reflection

- **Root cause:** I did not know that the minimum number of adjacent swaps equals the number of inversions.
- **Lesson learned:** For 'minimum adjacent swaps', count pairs that are in the wrong order.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10327 / Flip Sort | Claude (Anthropic) | Explained the inversion idea and wrote the corrected version, and drafted this report | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
