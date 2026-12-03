#include <iostream>
#include <cmath>
using namespace std;
int main() {
	int a = 0, b = 0, n = 0;
	while (cin >> a >> b) {
		int count = 0;
		if (a == 0 && b == 0) {
			break;
		} 
		for (int i = a; i<=b; i++) {
			n = sqrt(i);
			if (n*n == i) count += 1;
		}
		cout << count << "\n";
	}
	return 0;
}
