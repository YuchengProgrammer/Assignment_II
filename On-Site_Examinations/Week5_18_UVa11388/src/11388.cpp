#include <iostream>
using namespace std;
int main() {
	int t = 0;
	long long a, b; // the input is G and L, not two numbers whose GCD/LCM we need
	cin >> t;
	while (t--) {
		cin >> a >> b;
		// fix: a pair with gcd = a and lcm = b exists only if a divides b,
		// and then the pair with the smallest first number is (a, b) itself
		if (b % a != 0) cout << -1 << "\n";
		else cout << a << " " << b << "\n";
	}
	return 0;
}
