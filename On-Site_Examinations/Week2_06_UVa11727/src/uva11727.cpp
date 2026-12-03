#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
	int t;
	cin >> t;
	vector<int> v(3);
	for (int i = 1; i<t+1; i++) {
		cin >> v[0] >> v[1] >> v[2];
		sort(v.begin(), v.end());
		cout << "Case " << i << ": " << v[1] << "\n";
	}
}