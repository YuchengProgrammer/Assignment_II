class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> s1(nums1.begin(), nums1.end());
        unordered_set<int> same;

        for(int i : nums2) {
            if(s1.count(i)) {
                same.insert(i);
            }
        }
        return vector<int>(same.begin(), same.end());
    }
};
