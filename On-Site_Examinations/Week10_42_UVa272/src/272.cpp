#include <bits/stdc++.h>
using namespace std;

int main() {
	string line;
	string nline;
	bool open = true; // moved out of the loop: a quote can open on one line and close on a later line
	while(getline(cin, line)) {
		nline = "";
		for(char c : line) {
			if(c == '"' && open) {
				open = false;
				nline += "``";
			}else if (c == '"') {
				nline += "''";
				open = true;
			}else {
				nline += c;
			}
		}
		cout << nline << '\n';
	}
		
	return 0;
}
