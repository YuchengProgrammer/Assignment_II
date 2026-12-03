#include <iostream>
using namespace std;
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = 0;
    int sum;
    while (cin >> n && n!=0) {
        sum = 0;
        while (n>0) {
            sum += n%10;
            n /= 10;
            if (n==0) {
                if (sum<10) {
                    break;
                } else {
                    n = sum;
                    sum = 0;                    
                }
            }
        }
        cout << sum << "\n";
    }
    return 0;
}