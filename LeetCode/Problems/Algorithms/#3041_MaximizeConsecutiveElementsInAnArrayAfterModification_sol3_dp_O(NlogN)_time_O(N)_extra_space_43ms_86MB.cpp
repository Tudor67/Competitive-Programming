class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        const int N = nums.size();

        vector<int> sortedNums = nums;
        sort(sortedNums.begin(), sortedNums.end());

        // dp[x][i]: max length of a chain with consecutive elements
        //           when the last value is (sortedNums[i] + x)
        vector<vector<int>> dp(2, vector<int>(N));

        dp[0][0] = 1;
        dp[1][0] = 1;
        for(int i = 1; i < N; ++i){
            for(int x = 0; x <= 1; ++x){
                if(sortedNums[i - 1] + 2 == sortedNums[i] + x){
                    dp[x][i] = dp[1][i - 1] + 1;
                }else if(sortedNums[i - 1] + 1 == sortedNums[i] + x){
                    dp[x][i] = dp[0][i - 1] + 1;
                }else if(sortedNums[i - 1] == sortedNums[i] + x){
                    dp[x][i] = dp[0][i - 1];
                }else{
                    dp[x][i] = 1;
                }
            }
        }

        int maxLen = 0;
        for(int i = 0; i < N; ++i){
            maxLen = max(maxLen, max(dp[0][i], dp[1][i]));
        }

        return maxLen;
    }
};