class Solution {
private:
    int computeLCP(vector<vector<int>>& c, int i, int j){
        const int K = c.size();
        const int N = c[0].size();

        if(i > j){
            swap(i, j);
        }

        int lcp = 0;
        for(int k = K - 1; k >= 0; --k){
            int len = (1 << k);
            if(j + len - 1 < N && c[k][i] == c[k][j]){
                lcp += len;
                i += len;
                j += len;
            }
        }

        return lcp;
    }

public:
    int smallestUniqueSubarray(vector<int>& nums) {
        const int N = nums.size();
        const int LOG_N = log2(N);

        // suffix array
        vector<vector<int>> c(LOG_N + 2, vector<int>(N));
        for(int i = 0; i < N; ++i){
            c[0][i] = nums[i];
        }

        vector<array<int, 3>> v(N);
        for(int k = 1; k <= LOG_N + 1; ++k){
            int len = (1 << k);
            for(int i = 0; i < N; ++i){
                int l = c[k - 1][i];
                int r = (i + len / 2 < N ? c[k - 1][i + len / 2] : -1);
                v[i] = {l, r, i};
            }

            sort(v.begin(), v.end());

            int classID = 0;
            for(int i = 0; i < N; ++i){
                if((i > 0) && (v[i - 1][0] != v[i][0] || v[i - 1][1] != v[i][1])){
                    classID += 1;
                }
                c[k][v[i][2]] = classID;
            }
        }

        vector<int> p(N);
        for(int i = 0; i < N; ++i){
            p[c.back()[i]] = i;
        }

        // p[0] is the index of the smallest suffix of nums
        // p[1] is the index of the second smallest suffix of nums
        // ...
        // p[N - 1] is the index of the largest suffix of nums

        int minLen = N;
        for(int i = 0; i < N; ++i){
            int lcp1 = (i == 0 ? 0 : computeLCP(c, p[i - 1], p[i]));
            int lcp2 = (i == N - 1 ? 0 : computeLCP(c, p[i], p[i + 1]));
            int lcp = max(lcp1, lcp2);
            if(p[i] + lcp < N){
                minLen = min(minLen, lcp + 1);
            }
        }

        return minLen;
    }
};