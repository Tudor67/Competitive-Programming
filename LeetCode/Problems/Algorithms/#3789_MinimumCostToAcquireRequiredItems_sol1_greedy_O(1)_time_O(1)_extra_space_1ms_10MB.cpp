class Solution {
public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        long long minCost = 0;

        // Common Need
        int commonNeed = min(need1, need2);
        minCost += commonNeed * (long long)min(cost1 + cost2, costBoth);

        // Remaining Need
        minCost += (need1 - commonNeed) * (long long)min(cost1, costBoth);
        minCost += (need2 - commonNeed) * (long long)min(cost2, costBoth);

        return minCost;
    }
};