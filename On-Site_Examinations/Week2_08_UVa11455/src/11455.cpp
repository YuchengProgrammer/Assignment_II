#include <iostream>
#include <algorithm>
using namespace std;
int main() {
    int t = 0;
    long long s[4];
    cin >> t;
    for (int i = 0; i < t; i++) {
        cin >> s[0] >> s[1] >> s[2] >> s[3];
        sort(s, s + 4);
        if (s[0] == s[3]) {
            cout << "square" << endl;
        } else if (s[0] == s[1] && s[2] == s[3]) {
            cout << "rectangle" << endl;
        } else if (s[0] + s[1] + s[2] > s[3]) {
            cout << "quadrangle" << endl;
        } else {
            cout << "banana" << endl;
        }
    }
    return 0;
}
