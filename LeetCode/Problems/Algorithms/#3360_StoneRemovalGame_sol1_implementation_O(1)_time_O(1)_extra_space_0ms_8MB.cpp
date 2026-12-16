class Solution {
public:
    bool canAliceWin(int n) {
        int player = 0;
        int stones = 10;
        while(n >= stones && stones >= 1){
            n -= stones;
            stones -= 1;
            player ^= 1;
        }
        return (player == 1);
    }
};