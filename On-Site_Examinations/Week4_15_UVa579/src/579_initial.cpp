#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

int main() {
	int h = 0;
	int m = 0;
	string t = "";
	string trans = "";
	double d = 0;
	vector<int> v = {1, 5, 2, 10, 3, 15, 4, 20, 5, 25, 6, 30, 7, 35, 8, 40, 9, 45, 10, 50, 11, 55, 12, 0};
	while(cin >> t) {
		if (t.length() == 5) {
			trans = t.substr(0, 2);
			h = stod(trans);
			trans = t.substr(3, 2);
			m = stod(trans);
		}else if (t.length() == 4) {
			trans = t.substr(0, 2);
			h = stod(trans);
			trans = t.substr(2, 2);
			m = stod(trans);
		}
		if (h=m == 0) {
			break;
		}


	}
	return 0;
}
