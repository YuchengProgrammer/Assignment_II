#include <bits/stdc++.h>
using namespace std;
int main() {
	int t, n, b, c;
	string line;
	cin >> t;
	cin.ignore();
	for(int k=0;k<t;k++){
		vector<int> s;
		getline(cin, line);
		for(int i;i<line.length();i++){
			int b = line[i];
				s.push_back(b);
			}		 
		n = s[0];
		c = s[1];
		for(int i=1;i<=n;i++) {
			if(s[i] > c){
				c = s[i];
			}
			cout << endl;			
		}
		cout << "Case " << k+1 << ": " << c << "\n";		
	}
	return 0;	
}
