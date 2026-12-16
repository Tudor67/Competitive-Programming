class Solution {
private:
    vector<array<int, 3>> vTemp;
    vector<int> indices;
    vector<int> count;

    void countSort(vector<array<int, 3>>& v){
        const int N = v.size();

        vTemp.resize(N);
        countSort(v, 1);
        for(int i = 0; i < N; ++i){
            vTemp[i] = v[indices[i]];
        }

        countSort(vTemp, 0);
        for(int i = 0; i < N; ++i){
            v[i] = vTemp[indices[i]];
        }
    }

    void countSort(vector<array<int, 3>>& v, int dim){
        const int N = v.size();

        indices.assign(N, 0);
        count.assign(N + 1, 0);

        for(int i = 0; i < N; ++i){
            count[v[i][dim]] += 1;
        }

        for(int i = 1; i <= N; ++i){
            count[i] += count[i - 1];
        }

        for(int i = N - 1; i >= 0; --i){
            int val = v[i][dim];
            count[val] -= 1;
            indices[count[val]] = i;
        }
    }

public:
    int smallestUniqueSubarray(vector<int>& nums) {
        const int N = nums.size();
        const int LOG_N = log2(N);

        // suffix array for compressed nums
        vector<int> sortedNums = nums;
        sort(sortedNums.begin(), sortedNums.end());

        vector<vector<int>> c(2, vector<int>(N));
        for(int i = 0; i < N; ++i){
            c[0][i] = lower_bound(sortedNums.begin(), sortedNums.end(), nums[i]) - sortedNums.begin();
        }

        vector<array<int, 3>> v(N);
        for(int k = 1; k <= LOG_N + 1; ++k){
            int halfLen = 1 << (k - 1);
            for(int i = 0; i < N; ++i){
                int l = c[(k - 1) % 2][i] + 1;
                int r = (i + halfLen < N ? c[(k - 1) % 2][i + halfLen] + 1 : 0);
                v[i] = {l, r, i};
            }

            countSort(v);

            int classID = 0;
            for(int i = 0; i < N; ++i){
                if((i > 0) && (v[i - 1][0] != v[i][0] || v[i - 1][1] != v[i][1])){
                    classID += 1;
                }
                c[k % 2][v[i][2]] = classID;
            }
        }

        vector<int> rank = c[(LOG_N + 1) % 2];
        vector<int> p(N);
        for(int i = 0; i < N; ++i){
            p[rank[i]] = i;
        }

        // p[0] is the index of the smallest suffix of nums
        // p[1] is the index of the second smallest suffix of nums
        // ...
        // p[N - 1] is the index of the largest suffix of nums

        // kasai's algorithm
        vector<int> lcp(N - 1);
        for(int i = 0, k = 0; i < N; ++i){
            if(rank[i] == N - 1){
                k = 0;
            }else{
                int j = p[rank[i] + 1];
                while(max(i, j) + k < N && nums[i + k] == nums[j + k]){
                    k += 1;
                }
                lcp[rank[i]] = k;
                k = max(k - 1, 0);
            }
        }

        int minLen = N;
        for(int i = 0; i < N; ++i){
            int lcp1 = (i == 0 ? 0 : lcp[i - 1]);
            int lcp2 = (i == N - 1 ? 0 : lcp[i]);
            int maxLCP = max(lcp1, lcp2);
            if(p[i] + maxLCP < N){
                minLen = min(minLen, maxLCP + 1);
            }
        }

        return minLen;
    }
};