#include <bits/stdc++.h>
using namespace std;

int main() {
	string line;
	string nline;
	while(getline(cin, line)) {
		bool open = true;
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
