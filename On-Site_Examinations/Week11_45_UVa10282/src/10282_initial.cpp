#include<bits/stdc++.h>
using namespace std;

int main() {
	
	
	string line, w1, w2;
	map<string, string> words;
	
	while (true) {
		getline(cin, line);
		if(line == " ") {
			break;
		}
		stringstream ss(line);
		while(ss >> w1 >> w2) {
			words.insert({w2, w1});
		}
		
	}
	while(cin >> line) {
		if(words.count(line)) {
			cout << words[line] << '\n';
		}else cout << "eh\n";
	}
	
	return 0;
}
