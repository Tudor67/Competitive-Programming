class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        const int N = nums.size();

        vector<int> sortedNums = nums;
        sort(sortedNums.begin(), sortedNums.end());

        return min({sortedNums[N - 1] - sortedNums[2],
                    sortedNums[N - 2] - sortedNums[1],
                    sortedNums[N - 3] - sortedNums[0]});
    }
};