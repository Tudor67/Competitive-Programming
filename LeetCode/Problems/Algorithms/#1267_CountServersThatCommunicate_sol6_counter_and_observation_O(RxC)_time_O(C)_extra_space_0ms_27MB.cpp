class Solution {
public:
    int countServers(vector<vector<int>>& grid) {
        const int ROWS = grid.size();
        const int COLS = grid[0].size();
        const int SERVER_CELL = 1;

        vector<int> serversInCol(COLS);
        for(int row = 0; row < ROWS; ++row){
            for(int col = 0; col < COLS; ++col){
                if(grid[row][col] == SERVER_CELL){
                    serversInCol[col] += 1;
                }
            }
        }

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

            bool canCommunicate = (serversInRow >= 2) ||
                                  (serversInRow == 1 && serversInCol[serverCol] >= 2);

            if(canCommunicate){
                communicableServers += serversInRow;
            }
        }

        return communicableServers;
    }
};