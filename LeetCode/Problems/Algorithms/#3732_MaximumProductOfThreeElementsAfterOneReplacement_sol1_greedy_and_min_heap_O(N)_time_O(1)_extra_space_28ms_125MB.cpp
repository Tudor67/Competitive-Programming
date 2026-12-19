class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        priority_queue<int, vector<int>, greater<int>> minHeap;
        for(int num: nums){
            minHeap.push(abs(num));
            if((int)minHeap.size() > 2){
                minHeap.pop();
            }
        }

        long long max2 = minHeap.top(); minHeap.pop();
        long long max1 = minHeap.top(); minHeap.pop();

        return (max1 * max2 * 100'000);
    }
};