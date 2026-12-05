class Solution {
public:
    int minimumSumSubarray(vector<int>& nums, int l, int r) {
        const int N = nums.size();
        const int INF = INT_MAX;

        vector<int> prefSum(N + 1);
        for(int i = 1; i <= N; ++i){
            prefSum[i] = prefSum[i - 1] + nums[i - 1];
        }

        int minSum = INF;
        multiset<int> ms;
        for(int i = l; i <= N; ++i){
            ms.insert(prefSum[i - l]);
            if(i >= r + 1){
                ms.erase(ms.find(prefSum[i - (r + 1)]));
            }
            auto it = ms.lower_bound(prefSum[i]);
            if(it != ms.begin()){
                minSum = min(minSum, prefSum[i] - *prev(it));
            }
        }

        if(minSum == INF){
            minSum = -1;
        }

        return minSum;
    }
};