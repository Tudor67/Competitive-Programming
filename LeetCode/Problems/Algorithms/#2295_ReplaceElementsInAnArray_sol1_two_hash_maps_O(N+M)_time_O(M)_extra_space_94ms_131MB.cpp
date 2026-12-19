class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        const int N = nums.size();
        const int M = operations.size();

        unordered_map<int, int> prev;
        unordered_map<int, int> next;
        for(vector<int>& op: operations){
            int a = op[0];
            int b = op[1];
            if(prev.contains(a)){
                next[prev[a]] = b;
                prev[b] = prev[a];
            }else{
                next[a] = b;
                prev[b] = a;
            }
        }

        vector<int> res(N);
        for(int i = 0; i < N; ++i){
            if(next.contains(nums[i])){
                res[i] = next[nums[i]];
            }else{
                res[i] = nums[i];
            }
        }

        return res;
    }
};