#include <iostream>
using namespace std;
int main() {
	long long n;
	while (cin >> n && n != 0) {
		if(n%11 == 0) cout << n << " is a multiple of 11." << '\n';
		else cout << n << " is not a multiple of 11." << '\n';
	}
	return 0;
}
