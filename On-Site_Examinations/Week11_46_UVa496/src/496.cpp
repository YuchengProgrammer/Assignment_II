#include <bits/stdc++.h>
using namespace std;

int main() {
    string l1, l2;
    
    while (getline(cin, l1) && getline(cin, l2)) {
        stringstream s1(l1);
        stringstream s2(l2);
        vector<int> aset, bset;
        
        int x;
        while (s1 >> x) aset.push_back(x);
        while (s2 >> x) bset.push_back(x);

        int com = 0;
        for (int num : aset) {
            if (count(bset.begin(), bset.end(), num) > 0) com++;
        }

        if (com == aset.size() && com == bset.size()) {   // same elements, order does not matter
            cout << "A equals B\n";
        } else if (com == aset.size()) {
            cout << "A is a proper subset of B\n";
        } else if (com == bset.size()) {
            cout << "B is a proper subset of A\n";
        } else if (com == 0) {
            cout << "A and B are disjoint\n";
        } else {
            cout << "I'm confused!\n";
        }
    }
    
    return 0;
}
