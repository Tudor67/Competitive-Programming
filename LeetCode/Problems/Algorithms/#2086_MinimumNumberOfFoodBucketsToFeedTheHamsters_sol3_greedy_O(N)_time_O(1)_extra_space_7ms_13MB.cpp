class Solution {
public:
    int minimumBuckets(string hamsters) {
        const int N = hamsters.length();

        if(hamsters == "H" || hamsters == "HH"){
            return -1;
        }

        if(hamsters.starts_with("HH") || hamsters.ends_with("HH")){
            return -1;
        }

        if(hamsters.contains("HHH")){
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