#include<bits/stdc++.h>
using namespace std;

bool check(char a, char b) {
	if(a == 'M' && b == 'F' ) return true;
	else if(a == 'F' && b == 'M' ) return true;
	else return false;
}

int main() {	
	int t;
	cin >> t;
	cin.ignore();
	string line, rail;
	while(t--) {
		getline(cin, line);
		stringstream ss(line);
		
		int k = 1;
		char lsc = line[line.size()-1];
		while(ss >> rail) {
			if(!check(lsc, rail[0])) {
				cout << "NO LOOP\n";
				k = 0;
				break;
			}
			lsc = rail[1];
		}
		if(k) cout << "LOOP\n";
	}
	return 0;
}
