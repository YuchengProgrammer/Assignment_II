class Solution {
public:
    string defangIPaddr(string address) {
        string ans = "";
        for(int i = 0; i < address.size(); i++) {
            char c = address[i];
            if(c >= '0' && c < '10') ans += c;
            else if(c == '.') {
                ans += "[";
                ans += c;
                ans += "]";
            }
        }
        return ans;
    }
};
