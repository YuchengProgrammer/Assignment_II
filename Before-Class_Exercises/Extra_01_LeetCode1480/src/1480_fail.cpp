class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        vector<int> nnums;
        nnums[0] = nums[0];
        for(int i = 1; i <= nums.size(); i++) {
            nnums[i] = nnums[i-1] + nums[i];
        }
        return nnums;
    }
};
