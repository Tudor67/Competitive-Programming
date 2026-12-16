class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        const int N = items.size();

        vector<int> countOf(N + 1);
        for(vector<int>& item: items){
            int factor = item[0];
            countOf[factor] += 1;
        }

        vector<int> multiplesOf(N + 1);
        for(int i = 1; i <= N; ++i){
            if(countOf[i] >= 1){
                for(int j = i; j <= N; j += i){
                    multiplesOf[i] += countOf[j];
                }
            }
        }

        int minPrice = items[0][1];
        vector<pair<int, int>> v;
        for(vector<int>& item: items){
            int factor = item[0];
            int price = item[1];
            minPrice = min(minPrice, price);
            if(multiplesOf[factor] >= 2){
                v.push_back({price, multiplesOf[factor] - 1});
            }
        }

        sort(v.begin(), v.end());

        int res = 0;
        for(auto& [price, bonus]: v){
            if(price <= 2 * minPrice){
                int take = min(budget / price, bonus);
                budget -= (take * price);
                res += (2 * take);
            }
        }

        int take = budget / minPrice;
        budget -= take * minPrice;
        res += take;

        return res;
    }
};