class Solution {
public:
    int climbStairs(int n, vector<int>& costs) {
        vector<int> minCost(n + 1);
        for(int i = 1; i <= n; ++i){
            minCost[i] = INT_MAX;
            for(int j = i - 1; j >= max(0, i - 3); --j){
                minCost[i] = min(minCost[i], minCost[j] + costs[i - 1] + (i - j) * (i - j));
            }
        }
        return minCost[n];
    }
};