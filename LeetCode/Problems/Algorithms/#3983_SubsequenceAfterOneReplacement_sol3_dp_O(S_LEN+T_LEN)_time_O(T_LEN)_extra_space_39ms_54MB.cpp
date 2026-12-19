class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        const int S_LEN = s.length();
        const int T_LEN = t.length();

        if(S_LEN > T_LEN){
            return false;
        }

        // dp[k][tIdx]: max subsequence match of s and t[0 .. tIdx]
        //              when we replace at most k characters of t[0 .. tIdx]
        vector<vector<int>> dp(2, vector<int>(T_LEN));
        for(int sIdx = 0, tIdx = 0; tIdx < T_LEN; ++tIdx){
            if(sIdx < S_LEN && s[sIdx] == t[tIdx]){
                ++sIdx;
            }
            dp[0][tIdx] = sIdx;
        }

        dp[1][0] = 1;
        for(int tIdx = 1; tIdx < T_LEN; ++tIdx){
            int matchCurrContrib = (dp[1][tIdx - 1] < S_LEN && s[dp[1][tIdx - 1]] == t[tIdx] ? 1 : 0);
            int matchesWithoutCurrReplace = dp[1][tIdx - 1] + matchCurrContrib;
            int matchesWithCurrReplace = min(dp[0][tIdx - 1] + 1, S_LEN);
            dp[1][tIdx] = max(matchesWithoutCurrReplace, matchesWithCurrReplace);
        }

        return (dp[1][T_LEN - 1] == S_LEN);
    }
};