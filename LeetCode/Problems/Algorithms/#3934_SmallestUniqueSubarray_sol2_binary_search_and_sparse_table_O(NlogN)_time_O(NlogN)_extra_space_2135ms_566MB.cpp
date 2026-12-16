class Solution {
private:
    long long encode(long long a, long long b){
        return (a << 30) | b;
    }

    bool containsUniqueSubarray(int targetLen, vector<vector<int>>& ids, unordered_map<long long, int>& freq){
        const int N = ids[0].size();
        const int K = log2(targetLen);

        freq.clear();
        for(int i = 0, j = i + targetLen - 1; j < N; ++i, ++j){
            freq[encode(ids[K][i], ids[K][j - (1 << K) + 1])] += 1;
        }

        for(const auto& [_, idFreq]: freq){
            if(idFreq == 1){
                return true;
            }
        }
        
        return false;
    }

public:
    int smallestUniqueSubarray(vector<int>& nums) {
        const int N = nums.size();
        const int LOG_N = log2(N);

        vector<vector<int>> ids(LOG_N + 1, vector<int>(N));
        unordered_map<long long, int> idOf;
        auto updateIDs = [&](long long x) -> void {
            if(!idOf.contains(x)){
                int newID = idOf.size();
                idOf[x] = newID;
            }
        };

        for(int i = 0; i < N; ++i){
            updateIDs(nums[i]);
            ids[0][i] = idOf[nums[i]];
        }

        for(int k = 1; k <= LOG_N; ++k){
            int len = (1 << k);
            for(int i = 0; i + len - 1 < N; ++i){
                long long l = ids[k - 1][i];
                long long r = ids[k - 1][i + len / 2];
                long long lr = encode(l, r);
                updateIDs(lr);
                ids[k][i] = idOf[lr];
            }
        }

        int l = 1;
        int r = N;
        unordered_map<long long, int> freq;
        while(l != r){
            int mid = (l + r) / 2;
            if(containsUniqueSubarray(mid, ids, freq)){
                r = mid;
            }else{
                l = mid + 1;
            }
        }

        return r;
    }
};