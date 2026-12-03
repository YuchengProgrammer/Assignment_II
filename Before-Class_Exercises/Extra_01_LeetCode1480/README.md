# Code Review Report: LeetCode 1480 - Running Sum of 1d Array

## 1. Problem Information

- **Platform:** LeetCode
- **Problem ID:** 1480
- **Problem Title:** Running Sum of 1d Array
- **Problem Link:** https://leetcode.com/problems/running-sum-of-1d-array/
- **Language / Version:** C++17
- **Submission Result:** Runtime Error (initial) → Accepted (final) <!-- TODO: 確認 LeetCode 上的實際結果 -->
- **Source Code (Initial/Fail):** [src/1480_fail.cpp](./src/1480_fail.cpp)
- **Source Code (Final/Accepted):** [src/1480_accepted.cpp](./src/1480_accepted.cpp)
- **Review Date:** 2026-11-27

## 2. Problem Statement in My Own Words

- **Input:** 一個整數陣列 `nums`，長度 1 ~ 1000，每個值介於 -10⁶ ~ 10⁶。
- **Output:** 一個同樣長度的陣列，第 `i` 格是 `nums[0]` 加到 `nums[i]` 的總和。
- **Rules / Constraints:** 總和最大約 1000 × 10⁶ = 10⁹，`int` 裝得下。
- **Core task:** 算出前綴和（prefix sum）。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 第一個想法是每一格都從頭加到 `i`，但這樣是 O(n²)，會重複做很多加法。
- 後來發現第 `i` 格的答案就是「前一格的答案 + `nums[i]`」，所以只要掃一次。
- 第一版用新陣列 `nnums` 存答案，但宣告時沒有給長度，迴圈條件也寫成 `<=`，結果兩個地方都越界。

### Final Strategy

- 開一個長度 n 的陣列 `nnums`，先設 `nnums[0] = nums[0]`。
- 從 `i = 1` 掃到 `n-1`：`nnums[i] = nnums[i-1] + nums[i]`。
- **Why it works:** 迴圈不變式是「進入第 `i` 圈時，`nnums[0..i-1]` 已經是正確的前綴和」，所以 `nnums[i-1] + nums[i]` 剛好就是 `nums[0..i]` 的總和。
- **Edge cases:** n = 1（迴圈一次都不跑，直接回傳 `[nums[0]]`）、負數、總和接近 10⁹。

### Complexity Analysis

- **Time Complexity:** O(n)
- **Space Complexity:** O(n)，用來存答案陣列
- n ≤ 1000，O(n) 很輕鬆。

## 4. Pseudocode

```text
START
1. n ← nums 的長度
2. 建立長度 n 的陣列 nnums
3. nnums[0] ← nums[0]
4. FOR i FROM 1 TO n-1:
       nnums[i] ← nnums[i-1] + nums[i]
5. RETURN nnums
END
```

## 5. Fail Code vs Correct Code

### Fail Code

```cpp
class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        vector<int> nnums;
        nnums[0] = nums[0];
        for(int i = 1; i <= nums.size(); i++) {
            nnums[i] = nnums[i-1] + nums[i];
        }
        return nnums;
    }
};
```

**Why it failed:**

- `vector<int> nnums;` 的長度是 0，`nnums[0] = ...` 寫到不存在的格子（越界）。`vector` 的 `[]` 不會自動變大。
- 迴圈條件 `i <= nums.size()` 會讓 `i` 跑到 `n`，`nums[n]` 和 `nnums[n]` 又越界一次。
- 任何輸入都會觸發，例如 `[1,2,3,4]`。本機用 `-D_GLIBCXX_ASSERTIONS` 編譯時，第一個測資就會中止：`Assertion '__n < this->size()' failed.`

### Correct Code

```cpp
class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        vector<int> nnums(nums.size());   // allocate n slots before using []
        nnums[0] = nums[0];
        for (int i = 1; i < nums.size(); i++) {   // valid indices are 0..n-1
            nnums[i] = nnums[i-1] + nums[i];
        }
        return nnums;
    }
};
```

**Why it works:**

- `vector<int> nnums(nums.size())` 先開好 n 格，之後用 `[]` 存取 `0 ~ n-1` 都合法。
- `i < nums.size()` 讓 `i` 最多到 `n-1`，不會越界。

## 6. Test Evidence

測試程式：[src/test.cpp](./src/test.cpp)

```bash
g++ -std=c++17 -D_GLIBCXX_ASSERTIONS -DSOL='"1480_accepted.cpp"' test.cpp
```

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `[1,2,3,4]` | `[1,3,6,10]` | PASS | 題目範例 |
| Normal case | `[3,1,2,10,1]` | `[3,4,6,16,17]` | PASS | 題目範例 |
| Boundary case | `[5]`（n = 1） | `[5]` | PASS | 迴圈一次都不跑 |
| Edge case | `[-1,-2,3]` | `[-1,-3,0]` | PASS | 負數 |
| Stress case | 1000 個 10⁶ | 最後一格 10⁹ | PASS | 確認 `int` 不會溢位 |

一開始失敗的測資：fail 版本在第一個測資 `[1,2,3,4]` 就因越界被中止。修正長度宣告和迴圈條件後，全部通過。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 遞推式正確 `nnums[i] = nnums[i-1] + nums[i]` | 相同 |
| Edge Cases | n = 1 也會越界（`nnums` 是空的） | n = 1 直接回傳 `[nums[0]]` |
| Output Handling | 回傳空 vector（而且在那之前就已經越界） | 回傳長度 n 的答案 |
| Complexity | O(n)（但是會當掉） | O(n) |
| Code Quality | 陣列沒有初始化、迴圈界線錯誤 | 先配置大小、迴圈界線正確 |

### Reflection

- **Root cause:** TODO（請用自己的話寫。例如：把 `vector` 當成會自動變大的陣列；忘記索引只到 n-1）
- **Lesson learned:** TODO
- **Next action:** TODO

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 1480 / Running Sum of 1d Array | Claude | 解釋前綴和的解題思路與語法；指出 fail code 中的兩處越界；協助整理本報告與本機測試程式 | TODO（例如：自己重新提交到 LeetCode 並取得 Accepted） |

## 9. Final Re-review Checklist

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [ ] The AI usage record is complete and accurate.
