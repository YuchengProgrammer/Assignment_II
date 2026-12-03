#include <iostream>
using namespace std;
int main() {
	int t;
	cin >> t;
	int a, b, c, ans;

	for (int i;i<t;i++) {
		cin >> a >> b >> c;
		if (a > b && b > c) {
			ans = b;
		}else if (a < b && b > c && a > c) {
			ans = a;
		}else {
			ans = c;
		}
		cout << "Case " << i+1 << ": " << ans << "\n";
	}
  	return 0;
}
