class Solution {
public:
    int maxLength(vector<int>& nums) {
        const int N = nums.size();

        int maxLen = 0;
        for(int i = 0; i < N; ++i){
            int currProd = 1;
            int currLCM = nums[i];
            int currGCD = nums[i];
            for(int j = i; j < N; ++j){
                currProd *= nums[j];
                currLCM = lcm(currLCM, nums[j]);
                currGCD = gcd(currGCD, nums[j]);
                
                if(currProd == currLCM * currGCD){
                    maxLen = max(maxLen, j - i + 1);
                }else if(currProd > currLCM * currGCD){
                    break;
                }
            }
        }

        return maxLen;
    }
};