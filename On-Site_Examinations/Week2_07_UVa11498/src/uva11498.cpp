#include <iostream>
using namespace std;
int main() {
	int k, n, m, x, y;
	while (cin >> k) {
		cin >> n >> m;
		for (int i = 0; i<k; i++) {
			cin >> x >> y;
			if (x == n || y == m) {
				cout << "divisa" << "\n";
			}else if (x<n) {
				if (y>m) {
					cout << "NO" << "\n";
				}else {
					cout << "SO" << "\n";
				}
			}else {
				if (y>m) {
					cout << "NE" << "\n";
				}else {
					cout << "SE" << "\n";
				}
			}
		}
	}
	return 0;
}