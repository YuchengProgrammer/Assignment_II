#include <iostream>
using namespace std;
int main() {
    int t = 0;
    int a, b;
    cin >> t;
    for (int i;i<t;i++){
        cin >> a >> b;
        if (a<b){
            cout << "<\n";
        }else if (a==b){
            cout << "=\n";
        }else {
            cout << ">\n";
        }
    }
	return 0;
}
