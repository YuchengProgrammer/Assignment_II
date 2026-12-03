#include <bits/stdc++.h>
using namespace std;

int main() 
{
    int t;
    cin >> t;
    cin.ignore();
    
    string l, w;
    vector<pair<char, int>> words;
    while(t--) {
        getline(cin, l);
        stringstream ss(l);
        while(ss >> w) {
            for(char c : w) {
                if(isalpha(c)) {
                    c = toupper(c);
                    bool f = false;
                    for(auto &p : words) {
                        if(p.first == c) {
                            p.second++;
                            f = true;
                            break;
                        }
                    }
                    if(!f) words.push_back({c, 1});
                }
            }
        }
    }

    sort(words.begin(), words.end());
    stable_sort(words.begin(), words.end(), [] (const pair<char ,int>& a, const pair<char, int>& b) {
        return a.second > b.second;
    });

    for(const auto& [ch, cnt] : words) {
        cout << ch << " " << cnt << "\n";
    }
    return 0;
}
