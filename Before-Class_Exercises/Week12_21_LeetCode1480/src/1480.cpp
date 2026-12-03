class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        vector<int> nnums(nums.size());   // allocate n slots before using []
        nnums[0] = nums[0];
        for (int i = 1; i < nums.size(); i++) {   // valid indices are 0..n-1
            nnums[i] = nnums[i-1] + nums[i];
        }
        return nnums;
    }
};
