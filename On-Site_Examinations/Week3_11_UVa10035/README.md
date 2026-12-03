# Code Review Report: UVa 10035 - Primary Arithmetic

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10035 (Bonus)
- **Problem Title:** Primary Arithmetic
- **Problem Link:** https://onlinejudge.org/external/100/10035.pdf
- **Language / Version:** C++17 (g++)
- **Submission Result:** Incomplete -> Accepted
- **Source Code (Initial/Fail):** [src/10035_initial.cpp](./src/10035_initial.cpp)
- **Source Code (Final/Accepted):** [src/10035.cpp](./src/10035.cpp)
- **Review Date:** 2026-12-03

## 2. Problem Statement in My Own Words

- Input: pairs of unsigned integers (less than 10 digits), terminated by `0 0`.
- Output: how many carry operations happen when adding them digit by digit.
- Output wording changes: `No carry operation.`, `1 carry operation.`, `N carry operations.`

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- In class I started by reading a and b once and checking for `0 0`, but the `while ()` condition and the whole carry logic were missing.
- Open question at the time: how to look at the numbers column by column.

### Final Strategy

- Read pairs in a loop until `0 0`.
- Simulate column addition: take the last digit of each number plus the previous carry; if > 9, count a carry and keep carry = 1.
- Loop until both numbers become 0, so numbers of different length work.
- Edge cases: chained carries (999 + 1), different lengths, singular vs plural output.

### Complexity Analysis

- **Time Complexity:** O(d) per pair
- **Space Complexity:** O(1)
- Each test case does a constant or linear amount of work in its own size, well within the time limit.

## 4. Pseudocode

```text
START
1. WHILE read a, b AND NOT (a == 0 AND b == 0)
2.     count = 0, c = 0
3.     WHILE a != 0 OR b != 0
4.         IF a%10 + b%10 + c > 9 THEN count++, c = 1 ELSE c = 0
5.         a /= 10, b /= 10
6.     PRINT message by count
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main(){
	int a;
	int b;
	cin >> a >> b;
	while ()
		if (a ==0 && b==0)
			break;


}
```

**Why it failed:**

- Does not compile: `while ()` has no condition, and `main` has no output at all.
- Missing parts: reading inside the loop, the column-by-column carry counting, and the three output messages.

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main() {
    int num1 = 0, num2 = 0;
    int n1 = 0;
    int n2 = 0;
    int carry, c;    
    while (cin >> num1 >> num2 && (num1 != 0 || num2 != 0)) { //(判斷 && (條件1||條件2))
        carry = 0; //進位次數
        c = 0; // c進位+1
        while (num1 != 0 || num2 != 0) {
            n1 = num1%10;
            num1 /= 10;
            n2 = num2%10;
            num2 /= 10;
            if ((n1 + n2 +c)>9) {
                carry += 1;
                c = 1;
            }else {
                c = 0;
            }
        }
        if (carry == 0) cout << "No carry operation." << "\n";
        else if (carry == 1) cout << carry << " carry operation." << "\n";
        else cout << carry << " carry operations." << "\n";
    }
    return 0;
}
```

**Why it works:**

- Including the previous carry in each column catches chained carries like 999 + 1.
- The loop runs while either number still has digits, so different lengths are handled.

## 6. Test Evidence

Actual results below were produced by compiling `src/10035.cpp` with g++ and running each input.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | <code>123 456<br>555 555<br>123 594<br>0 0</code> | <code>No carry operation.<br>3 carry operations.<br>1 carry operation.</code> | <code>No carry operation.<br>3 carry operations.<br>1 carry operation.</code> ✅ | Sample input |
| Boundary case | <code>999999999 1<br>0 0</code> | <code>9 carry operations.</code> | <code>9 carry operations.</code> ✅ | Longest carry chain |
| Edge case | <code>5 5<br>0 0</code> | <code>1 carry operation.</code> | <code>1 carry operation.</code> ✅ | Singular wording |
| Stress case (if applicable) | N/A | - | - | Input sizes are small |

- Normal case: the initial version (`10035_initial.cpp`) gave a compile error instead of the expected output.
- Boundary case: the initial version (`10035_initial.cpp`) gave a compile error instead of the expected output.
- Edge case: the initial version (`10035_initial.cpp`) gave a compile error instead of the expected output.
- The final version passes all of these tests.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | Only reads once | Column simulation with carry |
| Edge Cases | None | Chained carry, different lengths |
| Output Handling | No output | Three message forms |
| Complexity | Same | Same |
| Code Quality | Empty `while ()` | Complete |

### Reflection

- **Root cause:** I did not yet know how to process two numbers digit by digit at the same time.
- **Lesson learned:** `% 10` and `/ 10` on both numbers in the same loop simulates column addition.
- **Next action:** Before submitting, run the sample plus one boundary and one edge case locally.

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10035 / Primary Arithmetic | Claude (Anthropic) | Organizing the archive and drafting this report from my code | Re-ran the tests above and checked the explanation against my code |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [ ] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
