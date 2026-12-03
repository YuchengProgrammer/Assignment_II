#include<bits/stdc++.h>
using namespace std;

int main() {
    int t, n, walk;
    cin >> t;
    while(t--) {
        cin >> n;
        vector<int> stores(n);
        for(int i = 0; i < n; i++) {
            cin >> stores[i];
        }
        walk = 2*(*max_element(stores.begin(), stores.end())-*min_element(stores.begin(), stores.end()));
        cout << walk << '\n';
    }

    return 0;
}
