class Solution {
public:
    int maxLength(vector<int>& nums) {
        const int N = nums.size();

        int maxLen = 2;
        int prod = 1;
        for(int l = 0, r = 0; r < N; ++r){
            while(gcd(prod, nums[r]) > 1){
                prod /= nums[l];
                l += 1;
            }
            prod *= nums[r];
            maxLen = max(maxLen, r - l + 1);
        }

        return maxLen;
    }
};