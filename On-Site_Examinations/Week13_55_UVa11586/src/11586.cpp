#include<bits/stdc++.h>
using namespace std;

int main() {	
	int t;
	cin >> t;
	cin.ignore();
	string line, rail;
	while(t--) {
		getline(cin, line);
		stringstream ss(line);
		
		// pieces can be placed in any order, so only the totals matter:
		// a loop needs at least 2 pieces and as many M ends as F ends
		int pieces = 0, m = 0, f = 0;
		while(ss >> rail) {
			pieces++;
			for(char c : rail) {
				if(c == 'M') m++;
				else if(c == 'F') f++;
			}
		}
		if(pieces > 1 && m == f) cout << "LOOP\n";
		else cout << "NO LOOP\n";
	}
	return 0;
}
