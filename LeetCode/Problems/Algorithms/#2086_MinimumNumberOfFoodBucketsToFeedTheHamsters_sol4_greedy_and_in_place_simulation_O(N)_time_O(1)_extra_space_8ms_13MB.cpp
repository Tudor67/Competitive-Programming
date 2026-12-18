class Solution {
public:
    int minimumBuckets(string hamsters) {
        const int N = hamsters.length();
        const char EMPTY = '.';
        const char HAMSTER = 'H';
        const char FED = '+';
        const char FOOD = 'F';

        // 1st iteration: one bucket for two hamsters
        for(int i = 1; i + 1 < N; ++i){
            if(hamsters[i - 1] == HAMSTER && hamsters[i] == EMPTY && hamsters[i + 1] == HAMSTER){
                hamsters[i - 1] = FED;
                hamsters[i] = FOOD;
                hamsters[i + 1] = FED;
            }
        }

        // 2nd iteration: one bucket for one hamster
        for(int i = 0; i < N; ++i){
            if(hamsters[i] == HAMSTER){
                if(i - 1 >= 0 && hamsters[i - 1] == EMPTY){
                    hamsters[i - 1] = FOOD;
                    hamsters[i] = FED;
                }else if(i + 1 < N && hamsters[i + 1] == EMPTY){
                    hamsters[i + 1] = FOOD;
                    hamsters[i] = FED;
                }
            }
        }

        int minFoodBuckets = count(hamsters.begin(), hamsters.end(), FOOD);
        if(hamsters.contains(HAMSTER)){
            minFoodBuckets = -1;
        }

        // restore the input string hamsters
        replace(hamsters.begin(), hamsters.end(), FED, HAMSTER);
        replace(hamsters.begin(), hamsters.end(), FOOD, EMPTY);

        return minFoodBuckets;
    }
};