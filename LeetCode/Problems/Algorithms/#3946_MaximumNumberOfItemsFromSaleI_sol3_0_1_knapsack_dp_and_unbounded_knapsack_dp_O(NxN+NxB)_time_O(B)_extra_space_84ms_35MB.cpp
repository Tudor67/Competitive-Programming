class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        const int N = items.size();

        // dp[b]: max items we can receive with budget b
        vector<int> dp(budget + 1);
        
        for(vector<int>& item: items){
            int factor = item[0];
            int price = item[1];

            int multiples = 0;
            for(vector<int>& other: items){
                if(other[0] % factor == 0){
                    multiples += 1;
                }
            }

            // buy the first copy of item i and get additional free copies
            for(int b = budget; b >= price; --b){
                dp[b] = max(dp[b], dp[b - price] + multiples);
            }

            // buy the 2nd, 3rd, ..., or xth copy of item i without additional free copies
            for(int b = 2 * price; b <= budget; ++b){
                dp[b] = max(dp[b], dp[b - price] + 1);
            }
        }

        return dp[budget];
    }
};