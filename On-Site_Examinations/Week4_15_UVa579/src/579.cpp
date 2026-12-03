#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;

int main() {
	int h = 0;
	int m = 0;
	string t = "";
	string trans = "";
	double d = 0;
	while(cin >> t) {
		// same parsing as my in-class version: "H:MM" (length 4) or "HH:MM" (length 5)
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
		// fix: "h=m == 0" assigned to h; the input ends at 0:00
		if (h == 0 && m == 0) {
			break;
		}
		// hour hand: 30 degrees per hour + 0.5 degrees per minute; minute hand: 6 degrees per minute
		d = fabs((h % 12) * 30.0 + m * 0.5 - m * 6.0);
		// print the smaller of the two angles
		if (d > 180) {
			d = 360 - d;
		}
		cout << fixed << setprecision(3) << d << "\n";
	}
	return 0;
}
