#include <iostream>
using namespace std;
int main() {
    long long a = 0, b = 0, r = 0;
    while (cin >> a >> b) {
        if (a>=b) r = a-b;
        else r = b-a;
        cout << r << "\n";
    }
    return 0;
}