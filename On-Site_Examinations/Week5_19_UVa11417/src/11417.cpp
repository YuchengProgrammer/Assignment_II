#include <iostream>
using namespace std;
long GCD(long a, long b) {
	long temp = a%b;
	while (temp != 0) {
		temp = a%b;
		a = b;
		b = temp;
	}
	return a;
	
}

int main() {
	int N = 0;
	while (cin >> N) {
		if (N == 0) break;
		int G=0;
		for(int i=1;i<N;i++) {
			for(int j=i+1;j<=N;j++) {
			G+=GCD(i,j);
			}
		}
		cout << G << "\n";
	}
	return 0;
}
