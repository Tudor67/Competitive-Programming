class Solution {
public:
    int longestMonotonicSubarray(vector<int>& nums) {
        const int N = nums.size();

        int maxLen = 1;
        int maxIncLen = 1;
        int maxDecLen = 1;
        for(int i = 1; i < N; ++i){
            if(nums[i - 1] < nums[i]){
                maxIncLen += 1;
                maxDecLen = 1;
                maxLen = max(maxLen, maxIncLen);
            }else if(nums[i - 1] > nums[i]){
                maxDecLen += 1;
                maxIncLen = 1;
                maxLen = max(maxLen, maxDecLen);
            }else{
                maxIncLen = 1;
                maxDecLen = 1;
            }
        }

        return maxLen;
    }
};