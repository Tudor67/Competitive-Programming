class Helper{
private:
    long long lSum;
    long long rSum;
    multiset<int> lSet;
    multiset<int> rSet;

    void moveFromLeftToRight(){
        int num = *prev(lSet.end());
        rSet.insert(*prev(lSet.end()));
        lSet.erase(prev(lSet.end()));
        lSum -= num;
        rSum += num;
    }

    void moveFromRightToLeft(){
        int num = *rSet.begin();
        lSet.insert(*rSet.begin());
        rSet.erase(rSet.begin());
        rSum -= num;
        lSum += num;
    }

public:
    Helper(){
        lSum = 0;
        rSum = 0;
    }

    void add(int num){
        lSet.insert(num);
        lSum += num;
        moveFromLeftToRight();
        if(lSet.size() < rSet.size()){
            moveFromRightToLeft();
        }
    }

    void remove(int num){
        if(lSet.contains(num)){
            lSet.erase(lSet.find(num));
            lSum -= num;
            if(lSet.size() < rSet.size()){
                moveFromRightToLeft();
            }
        }else{
            rSet.erase(rSet.find(num));
            rSum -= num;
            if(lSet.size() > rSet.size() + 1){
                moveFromLeftToRight();
            }
        }
    }

    long long computeMinCostToMakeAllEqual(){
        long long median = *prev(lSet.end());
        long long lSize = lSet.size();
        long long rSize = rSet.size();
        long long lCost = median * lSize - lSum;
        long long rCost = rSum - median * rSize;
        return lCost + rCost;
    }
};

class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        const int N = nums.size();
        const long long INF = LLONG_MAX / 10;

        // minCost[i]: min cost to equal all elements of nums[i .. i + x - 1]
        Helper helper;
        vector<long long> minCost(N - x + 1);
        for(int i = N - 1; i >= 0; --i){
            if(i + x < N){
                helper.remove(nums[i + x]);
            }
            helper.add(nums[i]);
            if(i + x - 1 < N){
                minCost[i] = helper.computeMinCostToMakeAllEqual();
            }
        }

        // dp[k][i]: min cost needed to have at least k non-overlapping subarrays
        //           of size exactly x in nums[i .. N - 1],
        //           where all elements within each subarray are equal
        vector<vector<long long>> dp(k + 1, vector<long long>(N + 1, INF));

        for(int i = N - x; i >= 0; --i){
            dp[1][i] = min(minCost[i], dp[1][i + 1]);
        }

        for(int t = 2; t <= k; ++t){
            for(int i = N - x; i >= 0; --i){
                long long skipCost = dp[t][i + 1];
                long long takeCost = minCost[i] + dp[t - 1][i + x];
                dp[t][i] = min(skipCost, takeCost);
            }
        }

        return dp[k][0];
    }
};