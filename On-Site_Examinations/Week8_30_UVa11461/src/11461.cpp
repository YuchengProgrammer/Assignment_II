#include <iostream>
#include <cmath>
using namespace std;

int main() {
	int a, b, cnt;
	long long n;
	while (cin >> a >> b ) {
		cnt = 0;
		if ( a == 0 && b == 0) break;
		for(int i=a; i<=b; i++) {
			long long k = (long long)sqrt((double)i);
			if ( (k * k) == i ) cnt++;
		}
		cout << cnt << '\n';
	}
	return 0;
}
