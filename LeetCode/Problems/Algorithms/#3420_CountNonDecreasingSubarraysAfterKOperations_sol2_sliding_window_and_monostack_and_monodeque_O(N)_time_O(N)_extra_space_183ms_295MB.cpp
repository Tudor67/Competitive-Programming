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
        deque<int> dq;

        for(int l = N - 1, r = N - 1; l >= 0; --l){
            int i = l + 1;
            while(i <= r && nums[l] > nums[i]){
                currOps += (min(nextGreater[i] - 1, r) - i + 1) *
                           (long long)(nums[l] - nums[i]);
                i = nextGreater[i];
            }

            while(!dq.empty() && nums[l] >= nums[dq.front()]){
                dq.pop_front();
            }

            dq.push_front(l);

            while(currOps > k){
                currOps -= (nums[dq.back()] - nums[r]);
                if(dq.back() == r){
                    dq.pop_back();
                }
                r -= 1;
            }

            validSubarrays += (r - l + 1);
        }

        return validSubarrays;
    }
};