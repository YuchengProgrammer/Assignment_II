#include <iostream>
using namespace std;
long gcd(long a, long b) {
	long temp = a%b;
	while (temp != 0) {
		temp = a%b;
		a = b;
		b = temp;
	}
	return a;
	
}
int main() {
	int t = 0;
	long a, b;
	long L = 0, G = 0;
	cin >> t;
	while (t--) {
		cin >> a >> b;
		G = gcd(a, b);
		L = (a/G)*b;
		if (a<0 || b<0) cout << -1 << "\n";
		else cout << G << " " << L << "\n";		
	}
	return 0;
}
