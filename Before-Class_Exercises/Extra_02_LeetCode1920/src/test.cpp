// Local test driver: g++ -std=c++17 -D_GLIBCXX_ASSERTIONS test.cpp
#include <bits/stdc++.h>
using namespace std;
#include "1920_accepted.cpp"

int main() {
    vector<pair<vector<int>, vector<int>>> cases = {
        {{0, 2, 1, 5, 3, 4}, {0, 1, 2, 4, 5, 3}},   // LeetCode example 1
        {{5, 0, 1, 2, 3, 4}, {4, 5, 0, 1, 2, 3}},   // LeetCode example 2
        {{0}, {0}},                                 // n = 1
        {{1, 0}, {0, 1}},                           // swap
    };
    vector<int> big(1000), want(1000);              // n = 1000, nums[i] = (i+1) % n
    for (int i = 0; i < 1000; i++) big[i] = (i + 1) % 1000, want[i] = (i + 2) % 1000;
    cases.push_back({big, want});
    for (auto& [in, w] : cases) {
        vector<int> copy = in;
        auto got = Solution().buildArray(copy);
        cout << (got == w ? "PASS" : "FAIL") << " n=" << in.size() << "\n";
    }
}
