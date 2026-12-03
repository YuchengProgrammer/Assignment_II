#include<bits/stdc++.h>
using namespace std;
int main() {
	long long n = 0;
	int bit;
	vector<long long> m;
	while(cin >>  n) {
		// fix: the input ends with any negative number, not only -1
		if (n < 0) break;
		// fix: 0 has no digits in the loop below, so print it directly
		if (n == 0) {
			cout << "0\n";
			continue;
		}
		m = {};
		while(n!=0) {
			bit = n%3;
			m.push_back(bit);
			n /= 3;
		}
		int l = m.size();
		for (int i=l-1;i>=0;i--){
			cout << m[i];
		}
		cout << "\n";
	}		
	return 0;
}
