class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = 0;
        long long max2 = 0;

        for(long long num: nums){
            num = abs(num);
            if(max1 < num){
                max2 = max1;
                max1 = num;
            }else if(max2 < num){
                max2 = num;
            }
        }

        return (max1 * max2 * 100'000);
    }
};