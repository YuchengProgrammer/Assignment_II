class Solution {
public:
    int addDigits(int num) {
        int s = num;
        while (s>9)
        {
        s = num%10;
        s += num/10;
        num = s;
        }
        return s;
    }
};
