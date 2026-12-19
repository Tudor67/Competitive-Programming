class Solution {
private:
    int matchingContrib(const string& A, int i, const string& B, int j){
        if(0 <= i && i < (int)A.length() && 0 <= j && j < (int)B.length() && A[i] == B[j]){
            return 1;
        }
        return 0;
    }
    
public:
    bool canMakeSubsequence(string s, string t) {
        const int S_LEN = s.length();
        const int T_LEN = t.length();

        if(S_LEN > T_LEN){
            return false;
        }

        int matches0 = matchingContrib(s, 0, t, 0);
        int matches1 = 1;
        for(int tIdx = 1; tIdx < T_LEN; ++tIdx){
            matches1 = max(matches1 + matchingContrib(s, matches1, t, tIdx),
                           min(matches0 + 1, S_LEN));
            matches0 = matches0 + matchingContrib(s, matches0, t, tIdx);
        }

        return (matches1 == S_LEN);
    }
};