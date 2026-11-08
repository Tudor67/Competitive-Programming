class Solution {
public:
    int minMoves(vector<int>& nums) {
        const long long N = nums.size();
        const long long MIN_NUM = *min_element(nums.begin(), nums.end());
        const long long INITIAL_SUM = accumulate(nums.begin(), nums.end(), (long long)0);
        return (INITIAL_SUM - MIN_NUM * N);
    }
};