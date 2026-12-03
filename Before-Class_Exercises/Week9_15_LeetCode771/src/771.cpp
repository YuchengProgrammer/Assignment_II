class Solution {
public:
    int numJewelsInStones(string jewels, string stones) {
        int cnt = 0;

        //找到包含並記數
        for(char i : jewels) {
            for(char j : stones)
                if(i == j) {
                    cnt++;
                }
        }
        //找到包含
        /*for(char i : jewels) {
            if(jewels.find(i) != string::npos) {
                cnt ++;
            }
        }*/
        return cnt; 
    }
};
