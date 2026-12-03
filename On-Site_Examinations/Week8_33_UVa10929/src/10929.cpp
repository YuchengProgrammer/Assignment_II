#include <iostream>
#include <string>
using namespace std;
int main() {
	// fix: the number can have up to 1000 digits, so read it as a string
	string n;
	while (cin >> n && n != "0") {
		// remainder mod 11 digit by digit: (r * 10 + digit) % 11
		int r = 0;
		for (char c : n) r = (r * 10 + (c - '0')) % 11;
		if(r == 0) cout << n << " is a multiple of 11." << '\n';
		else cout << n << " is not a multiple of 11." << '\n';
	}
	return 0;
}
