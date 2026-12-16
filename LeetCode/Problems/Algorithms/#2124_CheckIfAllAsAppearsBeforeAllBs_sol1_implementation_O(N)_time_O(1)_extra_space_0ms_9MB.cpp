class Solution {
public:
    bool checkString(string s) {
        const int N = s.length();

        for(int i = 0; i + 1 < N; ++i){
            if(s[i] == 'b' && s[i + 1] == 'a'){
                return false;
            }
        }

        return true;
    }
};