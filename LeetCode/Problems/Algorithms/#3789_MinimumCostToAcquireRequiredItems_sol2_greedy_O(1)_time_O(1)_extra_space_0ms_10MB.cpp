class Solution {
public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        long long case1 = need1 * (long long)cost1 + need2 * (long long)cost2;
        long long case2 = need1 * (long long)costBoth + max(0, need2 - need1) * (long long)cost2;
        long long case3 = max(0, need1 - need2) * (long long)cost1 + need2 * (long long)costBoth;
        return min(case1, min(case2, case3));
    }
};