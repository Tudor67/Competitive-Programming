class Solution {
public:
    int countServers(vector<vector<int>>& grid) {
        const int ROWS = grid.size();
        const int COLS = grid[0].size();
        const int SERVER_CELL = 1;

        int communicableServers = 0;
        for(int row = 0; row < ROWS; ++row){
            int serversInRow = 0;
            int serverCol = -1;
            for(int col = 0; col < COLS; ++col){
                if(grid[row][col] == SERVER_CELL){
                    serversInRow += 1;
                    serverCol = col;
                }
            }

            bool canCommunicate = (serversInRow >= 2);
            if(serversInRow == 1){
                for(int i = 0; i < ROWS; ++i){
                    if(i != row && grid[i][serverCol] == SERVER_CELL){
                        canCommunicate = true;
                        break;
                    }
                }
            }

            if(canCommunicate){
                communicableServers += serversInRow;
            }
        }

        return communicableServers;
    }
};