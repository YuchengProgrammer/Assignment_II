#include <iostream>
#include <vector>
using namespace std;
int main() {
	int n;
	// each test case: n, then n numbers; read until EOF
	while(cin >> n) {
		vector<int> v(n);
		for(int i=0; i<n; i++) cin >> v[i];
		// one adjacent swap fixes exactly one pair in the wrong order,
		// so the answer is the number of pairs i < j with v[i] > v[j]
		int op = 0;
		for(int i=0; i<n; i++) {
			for(int j=i+1; j<n; j++) {
				if(v[i] > v[j]) op++;
			}
		}
		cout << "Minimum exchange operations : " << op << '\n';
	}
	return 0;
}
