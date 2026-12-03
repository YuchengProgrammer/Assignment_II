#include<bits/stdc++.h>
using namespace std;

int main() {
	
	
	string line, w1, w2;
	map<string, string> words;
	
	// the separator is an empty line (""), not " "; also stop if input ends
	while (getline(cin, line) && !line.empty()) {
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
