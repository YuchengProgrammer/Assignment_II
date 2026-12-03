#include<bits/stdc++.h>
using namespace std;

int main() {
	int t, sum = 0, n;
	string s;
	cin >> t;
	for(int i = 0; i < t; i++) {
		cin >> s;
		if(s == "donate") {
			cin >> n;
			sum += n;
		}else if(s == "report") {
			cout << sum << '\n';
		}
	}
	return 0;
}
