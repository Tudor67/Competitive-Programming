class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        const int N = nums.size();

        long long minAverageDiff = LLONG_MAX;
        int minAverageDiffIndex = -1;
        long long leftSum = 0;
        long long rightSum = accumulate(nums.begin(), nums.end(), (long long)0);
        
        for(int i = 0; i < N; ++i){
            leftSum += nums[i];
            rightSum -= nums[i];
            long long leftAverage = leftSum / (i + 1);
            long long rightAverage = (i == N - 1 ? 0 : rightSum / (N - i - 1));
            long long currAverageDiff = abs(leftAverage - rightAverage);
            if(minAverageDiff > currAverageDiff){
                minAverageDiff = currAverageDiff;
                minAverageDiffIndex = i;
            }
        }

        return minAverageDiffIndex;
    }
};