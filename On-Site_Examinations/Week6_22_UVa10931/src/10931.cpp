#include<bits/stdc++.h>
using namespace std;
int main() {
	int n=0, c=0, bit=0;
	vector<int> m;
	while (cin >> n) 
	{	
		if(n==0) break;
		m = {};
		c = 0;
		while(n!=0) {
			bit = n%2;
			m.push_back(bit);
			n /= 2;		
		}
		
		cout << "The parity of ";
		int l = m.size();
		for (int i=l-1;i>=0;i--)
		{
			cout << m[i];
			if (m[i]==1)
			{	
				c+=1;
			}
		}
		cout << " is "<< c <<" (mod 2)." << "\n";
	}
	return 0;
	
}
