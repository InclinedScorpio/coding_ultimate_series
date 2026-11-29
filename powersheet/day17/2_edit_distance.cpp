// https://leetcode.com/problems/edit-distance/description/

class Solution {
public:

    // assume word1 is always larger, ind is for word1
    int helper(string& word1, string& word2, int ind1, int ind2, string currStr, vector<vector<int>>& dp) {

        if(currStr.size()==word2.size() && ind1>=word1.size()) return 0;
        if(dp[ind1][ind2]!=INT_MAX) return dp[ind1][ind2];

        // if char are same - just skip this one - don't do anything
        if(ind2<word2.size() && ind1<word1.size() && word1[ind1]==word2[ind2]) {
            return this->helper(word1, word2, ind1+1, ind2+1, currStr+word2[ind2], dp);
        }
        
        int insertFn=INT_MAX;
        // insert a word
        if(ind2<word2.size()) {
            int insertRes = this->helper(word1, word2, ind1, ind2+1, currStr+word2[ind2], dp);
            if(insertRes!=INT_MAX) insertFn = insertRes+1;
        }

        // delete a word
        int deleteFn = INT_MAX;
        if(ind1<word1.size()) {
            int deleteRes = this->helper(word1, word2, ind1+1, ind2, currStr, dp);
            if(deleteRes!=INT_MAX)  deleteFn = deleteRes+1;
        }

        int replaceFn=INT_MAX;
        // replace a word
        if(ind1<word1.size() && ind2<word2.size()) {
            int replaceRes = this->helper(word1, word2, ind1+1, ind2+1,  currStr+word2[ind2], dp);
            if(replaceRes!=INT_MAX) {
                replaceFn = replaceRes + 1;
            }
        }

        return dp[ind1][ind2] = min(insertFn, min(deleteFn, replaceFn));
    }

    int minDistance(string word1, string word2) {

        if(word2.size()> word1.size()) this->minDistance(word2, word1);

        vector<vector<int>> dp(word1.size()+1, vector<int>(word2.size()+1, INT_MAX));
        
        return this->helper(word1, word2, 0, 0, "", dp);
        
    }
};