class Solution {
private:
    long long computeTargetSum(int l, int r, vector<int>& nums, vector<vector<int>>& nxt, vector<vector<long long>>& sum){
        long long targetSum = 0;
        int i = l;
        for(int j = (int)nxt.size() - 1; j >= 0; --j){
            if(nxt[j][i] <= r){
                targetSum += sum[j][i];
                i = nxt[j][i];
            }
        }
        targetSum += (nums[i] * (long long)(r - i + 1));
        return targetSum;
    }

public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        const int N = nums.size();
        const int LOG_N = log2(N);

        vector<int> nextGreater(N, N);
        stack<int> st;
        for(int i = 0; i < N; ++i){
            while(!st.empty() && nums[st.top()] < nums[i]){
                nextGreater[st.top()] = i;
                st.pop();
            }
            st.push(i);
        }

        vector<vector<int>> nxt(LOG_N + 1, vector<int>(N + 1, N));
        vector<vector<long long>> sum(LOG_N + 1, vector<long long>(N + 1, 0));
        for(int i = 0; i < N; ++i){
            nxt[0][i] = nextGreater[i];
            sum[0][i] = nums[i] * (long long)(nxt[0][i] - i);
        }

        for(int j = 1; j <= LOG_N; ++j){
            for(int i = 0; i < N; ++i){
                nxt[j][i] = nxt[j - 1][nxt[j - 1][i]];
                sum[j][i] = sum[j - 1][i] + sum[j - 1][nxt[j - 1][i]];
            }
        }

        long long validSubarrays = 0;
        long long currSum = 0;
        for(int l = 0, r = 0; r < N; ++r){
            currSum += nums[r];
            while(computeTargetSum(l, r, nums, nxt, sum) - currSum > k){
                currSum -= nums[l];
                l += 1;
            }
            validSubarrays += (r - l + 1);
        }

        return validSubarrays;
    }
};