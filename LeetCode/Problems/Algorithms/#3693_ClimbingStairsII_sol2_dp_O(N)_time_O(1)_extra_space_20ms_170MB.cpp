class Solution {
public:
    int climbStairs(int n, vector<int>& costs) {
        vector<int> minCost(4);
        for(int i = 1; i <= n; ++i){
            minCost[i % 4] = INT_MAX;
            for(int j = i - 1; j >= max(0, i - 3); --j){
                minCost[i % 4] = min(minCost[i % 4], minCost[j % 4] + costs[i - 1] + (i - j) * (i - j));
            }
        }
        return minCost[n % 4];
    }
};