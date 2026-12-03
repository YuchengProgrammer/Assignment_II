#include <iostream>
using namespace std;
int main() {
    int t = 0;
    int a = 0, b = 0, c = 0, d = 0;
    cin >> t;
    for (int i;i<t;i++){
        cin >> a >> b >> c >>d;
        if (a==b && b==c && c==d && a==d) {
        	cout << "square" << endl;
        }else if (a==c || a==d) {
        	cout << "rectangle"  << endl;
		}else if ((a+b) > c && (a+b) > d && (a+c) > b && (a+c) > d && (a+d) > c && (a+d) > b && (c+b) > a && (c+b) > d && (d+b) > a && (d+b) > c && (c+d) > a && (c+d) > b ) {
			cout << "quadrangle" << endl;		
		}else {
			cout << "banana"  << endl;
		}
    }
	return 0;
}
