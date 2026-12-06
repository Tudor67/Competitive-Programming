class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        priority_queue<int, vector<int>, greater<int>> minHeap;
        priority_queue<int, vector<int>, less<int>> maxHeap;
        for(int num: nums){
            minHeap.push(num);
            maxHeap.push(num);
            if((int)minHeap.size() > 3){
                minHeap.pop();
                maxHeap.pop();
            }
        }

        int min3 = maxHeap.top(); maxHeap.pop();
        int min2 = maxHeap.top(); maxHeap.pop();
        int min1 = maxHeap.top(); maxHeap.pop();

        int max3 = minHeap.top(); minHeap.pop();
        int max2 = minHeap.top(); minHeap.pop();
        int max1 = minHeap.top(); minHeap.pop();

        return min({max1 - min3,
                    max2 - min2,
                    max3 - min1});
    }
};