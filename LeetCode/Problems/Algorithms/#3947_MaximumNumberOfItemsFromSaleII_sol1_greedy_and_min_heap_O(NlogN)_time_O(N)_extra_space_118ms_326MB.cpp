class Solution {
private:
    struct Item{
        int price;
        int bonus;

        struct DecCostComp{
            bool operator()(const Item& LHS, const Item& RHS) const{
                int lhsCost2 = (LHS.bonus == 0 ? 2 * LHS.price : LHS.price);
                int rhsCost2 = (RHS.bonus == 0 ? 2 * RHS.price : RHS.price);
                return (lhsCost2 > rhsCost2);
            }
        };
    };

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

        priority_queue<Item, vector<Item>, Item::DecCostComp> minHeap;
        for(vector<int>& item: items){
            int factor = item[0];
            int price = item[1];
            minHeap.push(Item(price, multiplesOf[factor] - 1));
        }

        int res = 0;
        while(!minHeap.empty() && budget >= 1){
            Item item = minHeap.top();
            minHeap.pop();

            if(item.bonus >= 1){
                if(budget >= item.price){
                    int take = min(budget / item.price, item.bonus);
                    budget -= (take * item.price);
                    res += (2 * take);
                    minHeap.push(Item(item.price, 0));
                }
            }else{
                if(budget >= item.price){
                    int take = budget / item.price;
                    budget -= (take * item.price);
                    res += take;
                }
            }
        }

        return res;
    }
};