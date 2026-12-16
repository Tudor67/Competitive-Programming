class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        const int N = items.size();

        int maxFactor = items[0][0];
        for(int i = 0; i < N; ++i){
            int factor = items[i][0];
            maxFactor = max(maxFactor, factor);
        }

        vector<int> countOf(maxFactor + 1);
        for(int i = 0; i < N; ++i){
            int factor = items[i][0];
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

        // prevDP[b]: max items we can receive with budget b (at previous iteration)
        // currDP[b]: max items we can receive with budget b (at current iteration)
        vector<int> prevDP(budget + 1);
        vector<int> currDP(budget + 1);

        for(int i = 0; i < N; ++i){
            int factor = items[i][0];
            int price = items[i][1];
            for(int j = 1; j * price <= budget; ++j){
                for(int b = j * price; b <= budget; ++b){
                    currDP[b] = max(currDP[b], prevDP[b - j * price] + (j - 1) + multiplesOf[factor]);
                }
            }
            copy(currDP.begin(), currDP.end(), prevDP.begin());
        }

        return currDP[budget];
    }
};