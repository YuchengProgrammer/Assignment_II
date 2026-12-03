#include <bits/stdc++.h>
#include <algorithm>
using namespace std;
int main() {
	int t, n, b;
	string line;
	cin >> t;
	cin.ignore();
	for(int k=0;k<t;k++){
		vector<int> s;
		getline(cin, line);
		for(int j;char i : line){
			j = i - '0';
			if (i != ' ') {
				s.push_back(j);
			}		 
		}
		n = s[0];
		b = s[1];
		for(int i=1;i<n;i++) {
			if(s[i] > b){
				b = s[i];
			}			
		}
		cout << "Case " << k+1 << ": " << b << "\n";
		
		
	}

	return 0;
	
}
