class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        const int N = arr.size();
        const int MODULO = 1'000'000'007;

        int oddSubarrays = 0;
        int prefParity = 0;
        vector<int> count(2);
        count[0] = 1;

        for(int elem: arr){
            prefParity ^= (elem % 2);
            oddSubarrays += count[prefParity ^ 1];
            oddSubarrays %= MODULO;
            count[prefParity] += 1;
        }

        return oddSubarrays;
    }
};