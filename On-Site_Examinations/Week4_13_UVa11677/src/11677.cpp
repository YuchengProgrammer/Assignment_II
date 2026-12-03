#include <iostream>
using namespace std;
int main() {
	int h1 = 0;
	int m1 = 0;
	int h2 = 0;
	int m2 = 0;
	int hr = 0;
	int min = 0;

	while(cin >> h1 >> m1 >> h2 >> m2) {

		if (h1 == 0 && m1 == 0 && h2 == 0 && m2 == 0) {
			break;
		}
		if (h2<h1) {
			hr = h2-h1+24;
		}else if (h2>h1){
			hr = h2-h1;
		}else {
			if (m1<m2){
				hr = h2-h1;
			}else if (m1>m2){
				hr = h2-h1+24;
			}else {
				// fix: same time means 0 hours (before, hr kept the previous case's value)
				hr = 0;
			}

		}
		if (m2<m1) {
			min = m2-m1+60;
			if (hr!=0){
				hr -= 1;
			}
		}else {
			min = m2-m1;
		}
		min += hr*60;
    	cout << min << "\n";
	}
	return 0;
}
