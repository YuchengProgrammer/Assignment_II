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
