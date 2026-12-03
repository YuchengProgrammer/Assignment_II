#include <iostream>
using namespace std;
int main() {
	long long n, k, used, butt;
	while(cin >> n >> k) {
		// smoke all n cigarettes first; every one leaves a butt
		used = n;
		butt = n;
		// fix: keep the leftover butts together with the butts from the new cigarettes
		while(butt >= k) {
			long long made = butt / k;   // new cigarettes from the butts
			used += made;
			butt = butt % k + made;      // leftover butts + butts of the new cigarettes
		}
		cout << used << '\n';
	}
	return 0;
}
