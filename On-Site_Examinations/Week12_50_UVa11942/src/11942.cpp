#include<bits/stdc++.h>
using namespace std;

int main() {
	int l, x, order, increase;
	vector<int> nums;
	cin >> l;
	cout << "Lumberjacks:\n";
	for(int i = 1; i <= l; i++) {
		order = 1;
		nums = {};
		increase = 0;
		for(int j = 1; j <= 10; j++) {
			cin >> x;
			nums.push_back(x);
		}
		if(nums[0]<nums[1]){
			increase = 1;
		}
		for(int k = 2; k < nums.size(); k++) {
			if(increase == 1 && nums[k-1]>nums[k]){
				order = 0;
				
				break;
			}
			if(increase == 0 && nums[k-1]<nums[k]){
				order = 0;
				break;
			}
		}
		if(order == 1) cout << "Ordered\n";
		else cout << "Unordered\n";
	}
}
