#include <iostream>
using namespace std;
int main() {
	long long n, k, used, butt, left;
	while(cin >> n >> k) {
		used = 0;
		butt = n;
		left = 0;
		if (n == 0) cout << 0 << '\n';
		else {
			while(butt >= k) {
			used += n;
			butt = n;
			n = butt / k;
			if (butt>=k) left += butt % k;
			}
		}
		used += left / k;
		cout << used << '\n';
	}
	return 0;
}
