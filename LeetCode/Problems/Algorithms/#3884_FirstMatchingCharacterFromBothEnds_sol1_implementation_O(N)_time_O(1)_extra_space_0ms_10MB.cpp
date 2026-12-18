class Solution {
public:
    int firstMatchingIndex(string s) {
        const int N = s.length();
        for(int i = 0, j = N - 1; i <= j; ++i, --j){
            if(s[i] == s[j]){
                return i;
            }
        }
        return -1;
    }
};