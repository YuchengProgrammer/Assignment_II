# Code Review Report: LeetCode 1920 - Build Array from Permutation

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 1920
- **Problem Title:** Build Array from Permutation
- **Problem Link:** https://leetcode.com/problems/build-array-from-permutation/
- **Language / Version:** C++17
- **Submission Result:** TODO（填入 LeetCode 上的實際結果）
- **Source Code (Initial/Fail):** TODO（如果有失敗的版本，放進 `src/` 並在這裡連結；沒有的話寫「無，第一次提交即通過」）
- **Source Code (Final/Accepted):** [src/1920_accepted.cpp](./src/1920_accepted.cpp)
- **Review Date:** 2026-11-27

## 2. Problem Statement in My Own Words

- **Input:** 長度 n（1 ~ 1000）的陣列 `nums`，裡面剛好是 `0 ~ n-1` 各出現一次（排列）。
- **Output:** 新陣列 `ans`，`ans[i] = nums[nums[i]]`。
- **Rules / Constraints:** 因為值都在 `0 ~ n-1`，所以拿 `nums[i]` 當索引不會越界。
- **Core task:** 照公式做「兩層查表」。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 公式已經給了，關鍵是看懂 `nums[nums[i]]`：先取 `nums[i]` 的值，再拿這個值當索引去查 `nums`。
- 風險：如果直接把結果寫回 `nums`，前面改過的值會被後面查到，答案就錯了，所以要另開一個陣列。
- 吸取 1480 的教訓，新陣列要先開好長度。

### Final Strategy

- 開長度 n 的 `ans`，`i` 從 0 跑到 n-1，`ans[i] = nums[nums[i]]`。
- **Why it works:** 過程中完全沒有改 `nums`，所以每次查到的都是原始值。
- **Edge cases:** n = 1（`[0]` → `[0]`）、n = 1000。

### Complexity Analysis

- **Time Complexity:** O(n)
- **Space Complexity:** O(n)，用來存 `ans`
- n ≤ 1000，綽綽有餘。（題目的 Follow-up 要求 O(1) 額外空間，作法是在同一格同時存新值和舊值：`nums[i] += n * (nums[nums[i]] % n)`，最後再除以 n。本解沒有採用。）

## 4. Pseudocode

```text
START
1. n ← nums 的長度
2. 建立長度 n 的陣列 ans
3. FOR i FROM 0 TO n-1:
       ans[i] ← nums[nums[i]]
4. RETURN ans
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
// TODO：貼上自己失敗或未完成的版本；如果第一次就通過，請刪掉這一段，改寫「無」並說明原因。
```

**Why it failed:**

- TODO

### Correct Code

```cpp
class Solution {
public:
    vector<int> buildArray(vector<int>& nums) {
        vector<int> ans(nums.size());
        for (int i = 0; i < nums.size(); i++) {
            ans[i] = nums[nums[i]];
        }
        return ans;
    }
};
```

**Why it works:**

- `ans` 先開好 n 格，索引 `0 ~ n-1` 都合法。
- `nums[i]` 一定在 `0 ~ n-1`，所以 `nums[nums[i]]` 也合法。
- 結果寫在 `ans`，沒有改到 `nums`，查表一定拿到原始值。

## 6. Test Evidence

測試程式：[src/test.cpp](./src/test.cpp)

```bash
g++ -std=c++17 -D_GLIBCXX_ASSERTIONS test.cpp
```

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `[0,2,1,5,3,4]` | `[0,1,2,4,5,3]` | PASS | 題目範例 1 |
| Normal case | `[5,0,1,2,3,4]` | `[4,5,0,1,2,3]` | PASS | 題目範例 2 |
| Boundary case | `[0]`（n = 1） | `[0]` | PASS | 最小輸入 |
| Edge case | `[1,0]` | `[0,1]` | PASS | 兩個元素互換 |
| Stress case | n = 1000，`nums[i] = (i+1) % n` | `ans[i] = (i+2) % n` | PASS | 最大輸入 |

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | TODO | 兩層查表 `nums[nums[i]]` |
| Edge Cases | TODO | n = 1 正確 |
| Output Handling | TODO | 回傳新陣列，不改原陣列 |
| Complexity | TODO | O(n) / O(n) |
| Code Quality | TODO | 先配置大小 |

### Reflection

- **Root cause:** TODO（請用自己的話寫）
- **Lesson learned:** TODO
- **Next action:** TODO

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 1920 / Build Array from Permutation | Claude | 解釋解題思路與語法（巢狀索引、range-for）；提供範例解法；協助整理本報告與本機測試程式 | TODO（例如：自己寫一次並提交到 LeetCode） |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [ ] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
