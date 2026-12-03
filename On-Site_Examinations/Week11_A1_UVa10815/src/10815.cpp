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
	string w, piece;
	set<string> words;
	while(cin >> w) {          // read until EOF; "stop" is not an end marker in this problem
		stringstream ss(t(w));
		while(ss >> piece) {   // insert every letter run, e.g. "well-known" -> "well", "known"
			words.insert(piece);
		}
	}

	for(string word : words) {
		cout << word << '\n';
	}	
	
	return 0;
}
