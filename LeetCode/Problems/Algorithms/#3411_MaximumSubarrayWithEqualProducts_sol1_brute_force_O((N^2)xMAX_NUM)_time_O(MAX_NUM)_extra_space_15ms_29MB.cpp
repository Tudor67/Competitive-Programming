class Solution {
private:
    void distributeFactors(int num, vector<int>& freq){
        for(int i = 2; i * i <= num; ++i){
            while(num % i == 0){
                freq[i] += 1;
                num /= i;
            }
        }
        if(num >= 2){
            freq[num] += 1;
        }
    }

public:
    int maxLength(vector<int>& nums) {
        const int N = nums.size();
        const int MAX_NUM = *max_element(nums.begin(), nums.end());

        int maxLen = 0;
        vector<int> leftFreq(MAX_NUM + 1);
        vector<int> rightFreq(MAX_NUM + 1);

        for(int i = 0; i < N; ++i){
            int currLCM = nums[i];
            int currGCD = nums[i];
            for(int j = i; j < N; ++j){
                currLCM = lcm(currLCM, nums[j]);
                currGCD = gcd(currGCD, nums[j]);
                fill(rightFreq.begin(), rightFreq.end(), 0);
                distributeFactors(currLCM, rightFreq);
                distributeFactors(currGCD, rightFreq);
                distributeFactors(nums[j], leftFreq);
                if(leftFreq == rightFreq){
                    maxLen = max(maxLen, j - i + 1);
                }
            }
            fill(leftFreq.begin(), leftFreq.end(), 0);
        }

        return maxLen;
    }
};