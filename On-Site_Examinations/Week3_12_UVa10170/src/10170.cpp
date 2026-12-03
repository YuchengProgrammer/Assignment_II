#include <iostream>
using namespace std;
int main() {
	long long S = 0;
	long long D = 0;
	// read every test case until EOF
	while (cin >> S >> D) {
		// a group of size S stays S days; skip whole groups until day D is inside one
		while (D > S) {
			D -= S;
			S++;
		}
		cout << S << "\n";
	}
	return 0;
}
