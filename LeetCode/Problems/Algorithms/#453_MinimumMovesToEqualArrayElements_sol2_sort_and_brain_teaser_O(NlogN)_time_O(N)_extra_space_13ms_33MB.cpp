class Solution {
public:
    int minMoves(vector<int>& nums) {
        const int N = nums.size();
        
        vector<int> sortedNums = nums;
        sort(sortedNums.begin(), sortedNums.end());

        int res = 0;
        for(int i = 1; i < N; ++i){
            res += (sortedNums[i] - sortedNums[i - 1]) * (N - i);
        }

        return res;
    }
};