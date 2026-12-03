#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	int s, x;
	vector<int> nums;
	while(cin >> s && s != 0){
		nums = {};
		for(int i = 0; i < s; i++) {
			cin >> x;
			nums.push_back(x);
		}
		sort(nums.begin(), nums.end());
		for(int i = 0; i < nums.size(); i++) {
			if(i > 0) cout << " ";   // space only between numbers, none after the last one
			cout << nums[i];
		}
		cout << "\n";
	}
	return 0;
}
