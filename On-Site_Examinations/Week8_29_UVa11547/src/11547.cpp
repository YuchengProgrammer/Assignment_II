#include <iostream>
using namespace std;
int main() {
	int t, n, result, ten;
	cin >> t;
	while(t--) {
		cin >> n;
		result = ( n * 567 / 9 + 7492 ) * 235 / 47 - 498;
		ten = result / 10 % 10;
		if (ten >= 0) cout << ten << "\n";
		else cout << ten*-1 << "\n";
		
	}
	return 0;
}
