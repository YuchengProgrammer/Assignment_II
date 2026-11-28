#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    double c;
    double d;
    for (int i = 0; i < t; i++)
    {
        cin >> c >> d;
        c += d * 5.0 / 9.0;
        cout << "Case " << (i + 1) << ": " << fixed << setprecision(2) << c << "\n";
    }
    return 0;
}