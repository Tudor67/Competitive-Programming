class Solution {
public:
    string digitSum(string s, int k) {
        string currStr = s;
        string nextStr;

        while((int)currStr.length() > k){
            nextStr.clear();

            int sum = 0;
            int currLen = currStr.length();
            for(int i = 0; i < currLen; ++i){
                sum += (currStr[i] - '0');
                if(i % k == k - 1 || i == currLen - 1){
                    nextStr += to_string(sum);
                    sum = 0;
                }
            }

            currStr = nextStr;
        }

        return currStr;
    }
};