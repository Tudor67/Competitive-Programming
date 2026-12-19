class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        const int S_LEN = s.length();
        const int SUB_LEN = sub.length();
        const int M = mappings.size();
        const int A = 'z' + 1;

        vector<vector<bool>> canReplace(A, vector<bool>(A));
        for(vector<char>& mapping: mappings){
            canReplace[mapping[0]][mapping[1]] = true;
        }

        for(int i = 0; i + SUB_LEN - 1 < S_LEN; ++i){
            bool isPossible = true;
            for(int j = 0; j < SUB_LEN; ++j){
                if(sub[j] != s[i + j] && !canReplace[sub[j]][s[i + j]]){
                    isPossible = false;
                    break;
                }
            }
            if(isPossible){
                return true;
            }
        }

        return false;
    }
};