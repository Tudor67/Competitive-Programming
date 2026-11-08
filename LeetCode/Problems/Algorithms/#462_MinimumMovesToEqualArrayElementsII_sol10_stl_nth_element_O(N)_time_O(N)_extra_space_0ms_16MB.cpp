class Solution {
public:
    int minMoves2(vector<int>& nums) {
        const int N = nums.size();

        vector<int> v = nums;
        nth_element(v.begin(), v.begin() + N / 2, v.end());

        int ops = 0;
        int median = v[N / 2];
        for(int i = 0; i < N; ++i){
            ops += abs(median - v[i]);
        }

        return ops;
    }
};