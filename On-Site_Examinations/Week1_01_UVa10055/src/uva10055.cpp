#include <iostream>
#include <cmath>
using namespace std;

int main()
{   
    ios_base::sync_with_stdio(false); //預設情況下，C++ 會將自己的串流(cin/cout)與 C 的串流(scanf/printf)進行同步，以便混用。關閉這個同步可以移除沈重的相容性開銷。
    cin.tie(NULL); //加速輸入/輸出
    long long a; // input <= 2^32，超過int(2^31)最大能夠裝載的極限(21 億)，如果硬塞進 int 裡面，會發生整數溢位(Integer Overflow)，所以用long long(9*10^18)儲存。
    long long b;
    while (cin >> a >> b)
    {   
        cout << abs(a-b) << "\n";
    }
    return 0;
}