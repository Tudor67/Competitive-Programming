class RollingHash{
private:
    const long long BASE;
    const long long MODULO;
    vector<long long> h;
    vector<long long> p;

public:
    RollingHash(const long long BASE, const long long MODULO, const vector<int>& NUMS):
                BASE(BASE), MODULO(MODULO){
        const int N = NUMS.size();

        p.assign(N, 1);
        for(int i = 1; i < N; ++i){
            p[i] = p[i - 1] * BASE % MODULO;
        }

        h.assign(N, 0);
        h[0] = NUMS[0] % MODULO;
        for(int i = 1; i < N; ++i){
            h[i] = (h[i - 1] * BASE + NUMS[i]) % MODULO;
        }
    }

    int getSize(){
        return h.size();
    }

    long long getHash(const int L, const int R){
        if(L == 0){
            return h[R];
        }
        return (h[R] - h[L - 1] * p[R - (L - 1)] % MODULO + MODULO) % MODULO;
    }
};

class Solution {
private:
    bool containsUniqueSubarray(int targetLen, RollingHash& rh1, RollingHash& rh2, unordered_map<long long, int>& freq){
        const int N = rh1.getSize();

        freq.clear();
        for(int i = 0, j = i + targetLen - 1; j < N; ++i, ++j){
            freq[(rh1.getHash(i, j) << 30) | rh2.getHash(i, j)] += 1;
        }

        for(const auto& [_, hashFreq]: freq){
            if(hashFreq == 1){
                return true;
            }
        }
        
        return false;
    }

public:
    int smallestUniqueSubarray(vector<int>& nums) {
        const int N = nums.size();
        const long long BASE = 100'003;
        const long long MODULO1 = 1'000'000'007;
        const long long MODULO2 = 1'000'000'009;

        RollingHash rh1(BASE, MODULO1, nums);
        RollingHash rh2(BASE, MODULO2, nums);
        unordered_map<long long, int> freq;

        int l = 1;
        int r = N;
        while(l != r){
            int mid = (l + r) / 2;
            if(containsUniqueSubarray(mid, rh1, rh2, freq)){
                r = mid;
            }else{
                l = mid + 1;
            }
        }

        return r;
    }
};