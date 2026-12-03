class Solution {
public:
    int maximum69Number (int num) {
        int digit[4] = {0};
        int n = 0;
        // store the digits, lowest digit first
        while (num > 0) {
            digit[n++] = num % 10;
            num /= 10;
        }
        // from the highest digit, change the first 6 into 9
        for (int i = n - 1; i >= 0; i--) {
            if (digit[i] == 6) {
                digit[i] = 9;
                break;
            }
        }
        // rebuild the number
        int result = 0;
        for (int i = n - 1; i >= 0; i--) {
            result = result * 10 + digit[i];
        }
        return result;
    }
};
