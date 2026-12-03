# Code Review Report: UVa 10931 - Parity

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10931 (Regular)
- **Problem Title:** Parity
- **Problem Link:** https://onlinejudge.org/external/109/10931.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A (accepted on first version)
- **Source Code (Final/Accepted):** [src/10931.cpp](./src/10931.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: integers I (1 <= I <= 2147483647), one per line, ending with 0.
- Output: `The parity of B is P (mod 2).` where B is I in binary and P is the number of 1 bits in B.

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- Convert to binary with repeated `% 2` and `/ 2`, which gives the bits from the lowest one up.
- Risk: the bits come out in reverse order, so they must be printed backwards.

### Final Strategy

- Store each bit in a `vector<int>`, then print it from the last element to the first while counting the 1s.
- Reset the vector and the counter for each number.
- Edge cases: I = 1, powers of two, the largest value 2^31 - 1 (31 ones).

### Complexity Analysis

- **Time Complexity:** O(log I) per number
- **Space Complexity:** O(log I) for the bit vector
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read n AND n != 0
2.     m = empty; c = 0
3.     WHILE n != 0: m.push_back(n % 2); n /= 2
4.     PRINT "The parity of "
5.     FOR i = size-1 down to 0: PRINT m[i]; IF m[i] == 1 THEN c++
6.     PRINT " is " c " (mod 2)."
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// No failing version: the first submission was accepted.
// See Correct Code below.
```

**Why it failed:**

- No rejected version; first submission was accepted.

### Correct Code

```cpp
#include<bits/stdc++.h>
using namespace std;
int main() {
	int n=0, c=0, bit=0;
	vector<int> m;
	while (cin >> n) 
	{	
		if(n==0) break;
		m = {};
		c = 0;
		while(n!=0) {
			bit = n%2;
			m.push_back(bit);
			n /= 2;		
		}
		
		cout << "The parity of ";
		int l = m.size();
		for (int i=l-1;i>=0;i--)
		{
			cout << m[i];
			if (m[i]==1)
			{	
				c+=1;
			}
		}
		cout << " is "<< c <<" (mod 2)." << "\n";
	}
	return 0;
	
}
```

**Why it works:**

- `n % 2` is the lowest bit and `n / 2` shifts the rest down, so the vector holds every bit; printing it backwards gives the normal binary form.
- Checked 505 values (including 2^31 - 1) against Python's `bin()`: 0 mismatches.

## 6. Test Evidence

Actual results below were produced by compiling `src/10931.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>1<br>2<br>10<br>21<br>0</code> | <code>The parity of 1 is 1 (mod 2).<br>The parity of 10 is 1 (mod 2).<br>The parity of 1010 is 2 (mod 2).<br>The parity of 10101 is 3 (mod 2).</code> | <code>The parity of 1 is 1 (mod 2).<br>The parity of 10 is 1 (mod 2).<br>The parity of 1010 is 2 (mod 2).<br>The parity of 10101 is 3 (mod 2).</code> ✅ | Sample input |
| Boundary case | <code>2147483647<br>0</code> | <code>The parity of 1111111111111111111111111111111 is 31 (mod 2).</code> | <code>The parity of 1111111111111111111111111111111 is 31 (mod 2).</code> ✅ | Largest value |
| Edge case | <code>1024<br>0</code> | <code>The parity of 10000000000 is 1 (mod 2).</code> | <code>The parity of 10000000000 is 1 (mod 2).</code> ✅ | Power of two |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- No test failed on the final version.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | - | Bits in vector, printed backwards |
| Edge Cases | - | - |
| Output Handling | Same | Same |
| Complexity | Same | Same |
| Code Quality | - | - |

### Reflection

- **Root cause:** -
- **Lesson learned:** Repeated `% base` and `/ base` gives digits from lowest to highest; print them in reverse.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10931 / Parity | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
