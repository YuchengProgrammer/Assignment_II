#include <bits/stdc++.h>
using namespace std;
int main() {
	int t, n, x, c;
	cin >> t;
	for(int k=0;k<t;k++){
		// fix: read the numbers with cin >> instead of splitting the line into characters,
		// so multi-digit speeds (like 10 or 10000) are read as whole numbers
		cin >> n;
		c = 0;
		for(int i=0;i<n;i++) {
			cin >> x;
			if(x > c){
				c = x;
			}
		}
		cout << "Case " << k+1 << ": " << c << "\n";
	}
	return 0;
}
