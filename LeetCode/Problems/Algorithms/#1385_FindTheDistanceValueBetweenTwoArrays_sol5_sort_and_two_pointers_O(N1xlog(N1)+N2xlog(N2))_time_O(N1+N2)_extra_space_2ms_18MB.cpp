class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        const int N1 = arr1.size();
        const int N2 = arr2.size();

        vector<int> sortedArr1 = arr1;
        sort(sortedArr1.begin(), sortedArr1.end());

        vector<int> sortedArr2 = arr2;
        sort(sortedArr2.begin(), sortedArr2.end());

        int res = 0;
        int index2 = 0;
        for(int num1: sortedArr1){
            while(index2 < N2 && sortedArr2[index2] < num1){
                ++index2;
            }
            bool isClose = (index2 < N2 && sortedArr2[index2] - num1 <= d) ||
                           (index2 > 0 && num1 - sortedArr2[index2 - 1] <= d);
            if(!isClose){
                ++res;
            }
        }

        return res;
    }
};