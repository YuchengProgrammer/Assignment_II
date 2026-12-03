#include <iostream>
using namespace std;
int main() {
	int t = 0;
	cin >> t;
	int a = 0, b = 0;
	for (int i = 0; i<t; i++) {
		cin >> a >> b;
		if (a<b) {
			cout << "<" << "\n";
		}else if (a>b) {
			cout << ">" << "\n";
		}else {
			cout << "=";
		}
	}
	return 0;
}