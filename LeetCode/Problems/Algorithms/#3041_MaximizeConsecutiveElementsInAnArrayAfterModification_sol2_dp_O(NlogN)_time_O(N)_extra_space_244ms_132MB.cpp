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
                dp[x][i] = 1;
                for(auto [prevNum, prevDP]: vector<pair<int, int>>{{sortedNums[i - 1], dp[0][i - 1]},
                                                                   {sortedNums[i - 1] + 1, dp[1][i - 1]}}){
                    if(prevNum + 1 == sortedNums[i] + x){
                        dp[x][i] = max(dp[x][i], prevDP + 1);
                    }else if(prevNum == sortedNums[i] + x){
                        dp[x][i] = max(dp[x][i], prevDP);
                    }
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