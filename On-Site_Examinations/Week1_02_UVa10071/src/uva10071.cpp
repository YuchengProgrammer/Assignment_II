#include <iostream>
using namespace std;

int main()
{   
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int v = 0;
    int t = 0;
    while (cin >> v >> t)
    {
        cout << 2 * v * t << "\n";
    }
    return 0;
}