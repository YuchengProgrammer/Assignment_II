#include<bits/stdc++.h>
using namespace std;

string t(string w) {
	for(char &c : w) {
	if(isalpha(c)) c = tolower(c);
	else c = ' ';
	}
	return w;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string w;
	set<string> words;
	while(cin >> w) {
		if(w == "stop") break;
		stringstream ss(t(w));
		while(ss >> w);
		words.insert(w);
	}

	for(string word : words) {
		cout << word << '\n';
	}	
	
	return 0;
}
