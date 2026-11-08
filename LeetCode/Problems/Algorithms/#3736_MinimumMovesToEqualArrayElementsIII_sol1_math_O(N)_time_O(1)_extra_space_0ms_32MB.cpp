class Solution {
public:
    int minMoves(vector<int>& nums) {
        const int N = nums.size();
        const int MAX_NUM = *max_element(nums.begin(), nums.end());
        const int INITIAL_SUM = accumulate(nums.begin(), nums.end(), 0);
        const int TARGET_SUM = N * MAX_NUM;
        return (TARGET_SUM - INITIAL_SUM);
    }
};