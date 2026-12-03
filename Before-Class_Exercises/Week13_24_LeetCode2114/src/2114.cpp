class Solution {
public:
    int mostWordsFound(vector<string>& sentences) {
        int cnt, cntMax = 0;
        for(string s : sentences) {
            char c;
            cnt = 1;
            for(int i = 0; i < s.size(); i++) {
                c = s[i];
                if(c == ' ' || c == '_') cnt++;
            }
            if(cnt > cntMax) cntMax = cnt;

        }
        return cntMax;
    }
};
