// https://leetcode.com/problems/longest-increasing-subsequence/description/

class Solution {
public:

    int helper(vector<int>& nums, int ind, unordered_map<int, int>& store) {
        int maxSeen=1;
        if(store.find(ind)!=store.end()) return store[ind];
        
        for(int i=ind+1;i<nums.size();i++) {
            if(nums[ind]<nums[i]) {
                maxSeen = max(maxSeen, helper(nums, i, store)+1);
            } 
        }
        return store[ind]=maxSeen;
    }

    int lengthOfLIS(vector<int>& nums) {
        unordered_map<int, int> store;
        int maxSeen=0;
        for(int i=0;i<nums.size();i++) {
            maxSeen = max(maxSeen, this->helper(nums, i, store));
        }
        return maxSeen;
    }
};