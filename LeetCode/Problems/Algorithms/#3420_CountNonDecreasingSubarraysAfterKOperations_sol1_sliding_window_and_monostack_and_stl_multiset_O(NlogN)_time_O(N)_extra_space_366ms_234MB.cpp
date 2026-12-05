class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        const int N = nums.size();

        vector<int> nextGreater(N, N);
        stack<int> st;
        for(int i = 0; i < N; ++i){
            while(!st.empty() && nums[st.top()] < nums[i]){
                nextGreater[st.top()] = i;
                st.pop();
            }
            st.push(i);
        }

        long long validSubarrays = 0;
        long long currOps = 0;
        multiset<int> ms;

        for(int l = N - 1, r = N - 1; l >= 0; --l){
            int i = l + 1;
            while(i <= r && nums[l] > nums[i]){
                currOps += (min(nextGreater[i] - 1, r) - i + 1) *
                           (long long)(nums[l] - nums[i]);
                i = nextGreater[i];
            }

            ms.insert(nums[l]);

            while(currOps > k){
                currOps -= (*prev(ms.end()) - nums[r]);
                ms.erase(ms.find(nums[r]));
                r -= 1;
            }

            validSubarrays += (r - l + 1);
        }

        return validSubarrays;
    }
};