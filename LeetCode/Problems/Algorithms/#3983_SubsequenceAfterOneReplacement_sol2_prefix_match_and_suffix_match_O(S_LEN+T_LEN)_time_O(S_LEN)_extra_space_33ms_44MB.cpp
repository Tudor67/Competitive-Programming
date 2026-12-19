class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        const int S_LEN = s.length();
        const int T_LEN = t.length();
        const int INF = INT_MAX / 2;

        if(S_LEN > T_LEN){
            return false;
        }

        vector<int> prefFirstMatch(S_LEN, INF);
        for(int sIdx = 0, tIdx = 0; sIdx < S_LEN && tIdx < T_LEN; ++tIdx){
            if(s[sIdx] == t[tIdx]){
                prefFirstMatch[sIdx] = tIdx;
                ++sIdx;
            }
        }

        vector<int> suffFirstMatch(S_LEN, INF);
        for(int sIdx = S_LEN - 1, tIdx = T_LEN - 1; sIdx >= 0 && tIdx >= 0; --tIdx){
            if(s[sIdx] == t[tIdx]){
                suffFirstMatch[sIdx] = tIdx;
                --sIdx;
            }
        }

        for(int i = 0; i < S_LEN; ++i){
            int prefIdx = (i >= 1 ? prefFirstMatch[i - 1] : -1);
            int suffIdx = (i + 1 < S_LEN ? suffFirstMatch[i + 1] : T_LEN);
            if(prefIdx != INF && suffIdx != INF && prefIdx + 1 < suffIdx){
                return true;
            }
        }

        return false;
    }
};