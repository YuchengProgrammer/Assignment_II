#include <iostream>
using namespace std;
int main() {
	int a = 0; // current channel
	int b = 0; // target channel
	int l = 0;
	int r = 0;

	while(cin >> a >> b) {
		if (a == -1 && b == -1) {
			break;
		}
		if (b>a) {
			l = b-a;
			r = (99-b) + (a-0+1);
		}else if (b<a) {
			l = (99-a) + (b-0+1);
			r = a-b;
		}else {
			// fix: same channel needs 0 presses (before, l and r kept the previous case's values)
			l = 0;
			r = 0;
		}
		if (l>=r) {
			cout << r << "\n";
		}else {
			cout << l << "\n";
		}
	}
    return 0;
}
