#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	
	string ins, as;
	int t, n, p, indx;
	cin >> t;
	while(t--){
		cin >> n;
		p = 0;
		vector<int> m(n);
		int i = 0;
		while(n--) {
			cin >> ins;
			if(ins == "LEFT") {
				p--;
				m[i] = -1;
				i++;
			}
			else if(ins == "RIGHT") {
				p++;
				m[i] = 1;
				i++;
			}
			else if(ins == "SAME") {
				cin >> as;
				cin >> indx;			
				if(m[indx-1] == -1) {
					p--;
					m[i] = -1;
					i++;
				} 
				else if(m[indx-1] == 1) {
					p++;
					m[i] = 1;
					i++;
				}
			}
		}
		cout << p << "\n";
	}
	return 0;
}
