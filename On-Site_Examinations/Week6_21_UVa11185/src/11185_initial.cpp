#include<bits/stdc++.h>
using namespace std;
int main() {
	long long n = 0;
	int bit;
	vector<long long> m;
	while(cin >>  n) {
		if (n == -1) break;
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
		/*for (int i:m) cout << i << "\n";
		cout << "\n" << m[ m.size()-1];
		cout << "\n" << m[ m.size()-2];
		cout << "\n" << m[ m.size()-3];*/
	}		
	return 0;
}
