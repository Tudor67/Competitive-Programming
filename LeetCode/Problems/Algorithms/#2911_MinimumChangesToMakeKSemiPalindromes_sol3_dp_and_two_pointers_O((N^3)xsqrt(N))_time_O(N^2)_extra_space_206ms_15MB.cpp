class Solution {
private:
    const int INF = 1'000'000'000 + 123;

    int computeMinChangesToMakeSemiPalindrome(const string& S, const int L, const int R){
        int ssLen = R - L + 1;
        int minChanges = INF;
        
        for(int divisor = 1; divisor < ssLen; ++divisor){
            if(ssLen % divisor == 0){
                int currChanges = 0;
                for(int delta = 0; delta < divisor; ++delta){
                    for(int i = L + delta, j = R - divisor + 1 + delta; i < j; i += divisor, j -= divisor){
                        if(S[i] != S[j]){
                            currChanges += 1;
                        }
                    }
                }
                minChanges = min(minChanges, currChanges);
            }
        }

        return minChanges;
    }

public:
    int minimumChanges(string s, int k) {
        const int N = s.length();

        vector<vector<int>> minChangesSP(N, vector<int>(N, INF));
        for(int i = 0; i < N; ++i){
            for(int j = i + 1; j < N; ++j){
                minChangesSP[i][j] = computeMinChangesToMakeSemiPalindrome(s, i, j);
            }
        }

        // dp[p][i]: min changes to partition s[i .. N - 1]
        //           into p semi-palindrome substrings
        vector<vector<int>> dp(k + 1, vector<int>(N, INF));

        for(int i = N - 1; i >= 0; --i){
            dp[1][i] = minChangesSP[i][N - 1];
        }

        for(int p = 2; p <= k; ++p){
            for(int i = N - 1; i >= 0; --i){
                for(int j = i + 1; j + 1 < N; ++j){
                    dp[p][i] = min(dp[p][i], minChangesSP[i][j] + dp[p - 1][j + 1]);
                }
            }
        }

        return dp[k][0];
    }
};