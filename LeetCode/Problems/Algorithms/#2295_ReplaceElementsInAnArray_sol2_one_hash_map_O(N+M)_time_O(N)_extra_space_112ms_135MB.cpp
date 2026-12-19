class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        const int N = nums.size();
        const int M = operations.size();

        unordered_map<int, int> indexOf;
        for(int i = 0; i < N; ++i){
            indexOf[nums[i]] = i;
        }

        for(vector<int>& op: operations){
            int a = op[0];
            int b = op[1];
            indexOf[b] = indexOf[a];
            indexOf.erase(a);
        }

        vector<int> res(N);
        for(const auto& [num, index]: indexOf){
            res[index] = num;
        }

        return res;
    }
};