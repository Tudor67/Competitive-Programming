class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        int res = 0;
        set<int> set2(arr2.begin(), arr2.end());

        for(int num1: arr1){
            auto it = set2.lower_bound(num1 - d);
            if(it == set2.end() || *it > num1 + d){
                ++res;
            }
        }

        return res;
    }
};