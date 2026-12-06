class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        vector<int> sortedNums = nums;
        sort(sortedNums.begin(), sortedNums.end());

        int maxLen = 0;
        unordered_map<int, int> dp;
        for(int x: sortedNums){
            dp[x + 1] = dp[x] + 1;
            dp[x] = dp[x - 1] + 1;
            maxLen = max(maxLen, max(dp[x + 1], dp[x]));
        }

        return maxLen;
    }
};