class Solution {
private:
    int computeMaxConsecutiveHamsters(const string& S){
        int maxConsH = 0;
        int currConsH = 0;
        for(char c: S){
            if(c == 'H'){
                currConsH += 1;
                maxConsH = max(maxConsH, currConsH);
            }else{
                currConsH = 0;
            }
        }
        return maxConsH;
    }

public:
    int minimumBuckets(string hamsters) {
        const int N = hamsters.length();

        if(computeMaxConsecutiveHamsters(hamsters) >= min(3, N)){
            return -1;
        }

        if(N >= 3 && hamsters[0] == 'H' && hamsters[1] == 'H'){
            return -1;
        }

        if(N >= 3 && hamsters[N - 2] == 'H' && hamsters[N - 1] == 'H'){
            return -1;
        }
        
        int minFoodBuckets = 0;
        int prevFoodBucket = INT_MIN;
        for(int i = 0; i < N; ++i){
            if(hamsters[i] == 'H'){
                if(prevFoodBucket == i - 1){
                    // the current hamster is already served by the previously placed bucket
                }else if(i + 1 == N || hamsters[i + 1] == 'H'){
                    // the right position is unavailable
                    // place a bucket to the left
                    prevFoodBucket = i - 1;
                    minFoodBuckets += 1;
                }else{
                    // prefer placing a bucket to the right
                    // allowing it to potentially serve the current hamster and the next one
                    prevFoodBucket = i + 1;
                    minFoodBuckets += 1;
                }
            }
        }

        return minFoodBuckets;
    }
};