class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        const int N1 = arr1.size();
        const int N2 = arr2.size();

        int res = 0;
        set<int> set2(arr2.begin(), arr2.end());

        for(int num1: arr1){
            bool isValid = true;
            auto it = set2.lower_bound(num1);
            if(it != set2.end() && *it - num1 <= d){
                isValid = false;
            }
            if(it != set2.begin() && num1 - *prev(it) <= d){
                isValid = false;
            }
            if(isValid){
                ++res;
            }
        }

        return res;
    }
};