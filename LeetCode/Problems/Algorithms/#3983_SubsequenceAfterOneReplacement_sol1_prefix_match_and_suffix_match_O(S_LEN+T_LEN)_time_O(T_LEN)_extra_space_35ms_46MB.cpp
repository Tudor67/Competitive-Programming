class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        const int S_LEN = s.length();
        const int T_LEN = t.length();

        if(S_LEN > T_LEN){
            return false;
        }

        vector<int> prefMatch(T_LEN);
        for(int sIdx = 0, tIdx = 0; tIdx < T_LEN; ++tIdx){
            if(sIdx < S_LEN && s[sIdx] == t[tIdx]){
                ++sIdx;
            }
            prefMatch[tIdx] = sIdx;
        }

        vector<int> suffMatch(T_LEN);
        for(int sIdx = S_LEN - 1, tIdx = T_LEN - 1; tIdx >= 0; --tIdx){
            if(sIdx >= 0 && s[sIdx] == t[tIdx]){
                --sIdx;
            }
            suffMatch[tIdx] = S_LEN - 1 - sIdx;
        }

        if(prefMatch[T_LEN - 1] == S_LEN){
            return true;
        }

        for(int i = 0; i < T_LEN; ++i){
            int currPrefMatch = (i == 0 ? 0 : prefMatch[i - 1]);
            int currSuffMatch = (i == T_LEN - 1 ? 0 : suffMatch[i + 1]);
            if(currPrefMatch + 1 + currSuffMatch >= S_LEN){
                return true;
            }
        }

        return false;
    }
};