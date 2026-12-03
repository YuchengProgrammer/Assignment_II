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
