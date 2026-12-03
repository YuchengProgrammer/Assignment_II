#include <bits/stdc++.h>
using namespace std;

int main() 
{
    string l;
    while(getline(cin, l)) {
        for(char c : l) cout << char(c - 7);
        cout << "\n";
    }
    return 0;
}
