class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        const int N = items.size();

        int maxFactor = items[0][0];
        for(vector<int>& item: items){
            int factor = item[0];
            maxFactor = max(maxFactor, factor);
        }

        vector<int> countOf(maxFactor + 1);
        for(vector<int>& item: items){
            int factor = item[0];
            countOf[factor] += 1;
        }

        vector<int> multiplesOf(maxFactor + 1);
        for(int i = 1; i <= maxFactor; ++i){
            if(countOf[i] >= 1){
                for(int j = i; j <= maxFactor; j += i){
                    multiplesOf[i] += countOf[j];
                }
            }
        }

        // dp[b]: max items we can receive with budget b
        vector<int> dp(budget + 1);
        for(vector<int>& item: items){
            int factor = item[0];
            int price = item[1];
            // buy the first copy of item i and get additional free copies
            for(int b = budget; b >= price; --b){
                dp[b] = max(dp[b], dp[b - price] + multiplesOf[factor]);
            }
            // buy the 2nd, 3rd, ..., or xth copy of item i without additional free copies
            for(int b = 2 * price; b <= budget; ++b){
                dp[b] = max(dp[b], dp[b - price] + 1);
            }
        }

        return dp[budget];
    }
};