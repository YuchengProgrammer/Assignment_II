#include <bits/stdc++.h>
using namespace std;
int main() {
	string text;
	vector<char> c = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};
	while(getline(cin, text)) {
		int cnt = 0;
		stringstream ss(text);
		string n;
		while(ss >> n) {
			cnt ++;
			if(n == "..." || n == "!" || n == "@" || n == "#" || n == "$" || n == "%" || n == "&" || n == "'" || n == "(" || n == ")" || n == "+" || n == "," || n == "-" || n == "." || n == "/" || n == "0" || n == "1" || n == "2" || n == "3" || n == "4" || n == "5" || n == "6" || n == "7" || n == "8" || n == "9" || n == ":" || n == ";" || n == "<" || n == "=" || n == ">" || n == "?"  || n == "["  || n == "]" || n == "\\" || n == "^" || n == "_" || n == "`" || n == "{" || n == "}" || n == "|" || n == "~") {
				cnt--;
			}
		}
		cout << cnt << "\n";
	}
	return 0;
}
