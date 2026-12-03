#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	int t, x;
	string line;
	vector<int> nums;
	cin >> t;
	cin.ignore();
	for(int i = 1 ; i <= t; i++) {
		nums = {};
		getline(cin, line);
		stringstream ss(line);
		while(ss >> x){
			nums.push_back(x);
		}
		sort(nums.begin(), nums.end());
		x = nums.size();
		if(x%2 == 0) {
			cout << "Case " << i << ": " << nums[x/2] << "\n";
		}else{
			cout << "Case " << i << ": " << nums[(x+1)/2] << "\n";
		}
		
	}
}
