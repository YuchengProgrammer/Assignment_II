class Solution {
public:
    string reverseWords(string s) {
        stringstream ss(s);
        string w;
        bool f = true;
        s = "";
        while(ss >> w) {
            reverse(w.begin(), w.end());
            if(f) {
                s += w;
                f = false;
            }else {
                s += " " + w;
            }
        }
        return s;
    }
};
