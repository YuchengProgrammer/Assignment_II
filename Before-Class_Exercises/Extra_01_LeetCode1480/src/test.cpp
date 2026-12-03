// Local test driver: g++ -std=c++17 -D_GLIBCXX_ASSERTIONS -DSOL='"1480_accepted.cpp"' test.cpp
#include <bits/stdc++.h>
using namespace std;
#include SOL

int main() {
    vector<pair<vector<int>, vector<int>>> cases = {
        {{1, 2, 3, 4}, {1, 3, 6, 10}},                    // normal
        {{5}, {5}},                                       // n = 1
        {{3, 1, 2, 10, 1}, {3, 4, 6, 16, 17}},            // normal
        {{-1, -2, 3}, {-1, -3, 0}},                       // negatives
        {vector<int>(1000, 1000000), {}},                 // max sum 1e9 fits int
    };
    for (int k = 1; k <= 1000; k++) cases.back().second.push_back(k * 1000000);
    for (auto& [in, want] : cases) {
        vector<int> copy = in;
        auto got = Solution().runningSum(copy);
        cout << (got == want ? "PASS" : "FAIL") << " n=" << in.size() << "\n";
    }
}
