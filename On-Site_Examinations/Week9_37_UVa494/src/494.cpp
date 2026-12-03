#include <bits/stdc++.h>
using namespace std;
int main() {
	string text;
	while(getline(cin, text)) {
		int cnt = 0;
		bool inWord = false;
		// fix: a word is a run of letters, so count every place where a run of letters starts
		// (works for "well-known", "12abc", "..." without listing every symbol)
		for(char ch : text) {
			if(isalpha((unsigned char)ch)) {
				if(!inWord) cnt++;
				inWord = true;
			} else {
				inWord = false;
			}
		}
		cout << cnt << "\n";
	}
	return 0;
}
