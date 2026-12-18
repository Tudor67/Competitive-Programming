class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long abLCM = lcm((long long)a, b);
        long long acLCM = lcm((long long)a, c);
        long long bcLCM = lcm((long long)b, c);
        long long abcLCM = lcm(abLCM, c);

        long long l = 1;
        long long r = 2'000'000'000;
        while(l != r){
            long long mid = (l + r) / 2;
            if(mid / a + mid / b + mid / c
             - mid / abLCM - mid / acLCM - mid / bcLCM
             + mid / abcLCM < n){
                l = mid + 1;
            }else{
                r = mid;
            }
        }

        return r;
    }
};