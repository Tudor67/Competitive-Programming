class Solution {
public:
    int countServers(vector<vector<int>>& grid) {
        const int ROWS = grid.size();
        const int COLS = grid[0].size();

        vector<int> rowCount(ROWS);
        vector<int> colCount(COLS);
        for(int row = 0; row < ROWS; ++row){
            for(int col = 0; col < COLS; ++col){
                if(grid[row][col] == 1){
                    ++rowCount[row];
                    ++colCount[col];
                }
            }
        }
        
        int communicableServers = 0;
        for(int row = 0; row < ROWS; ++row){
            for(int col = 0; col < COLS; ++col){
                if(grid[row][col] == 1 && (rowCount[row] > 1 || colCount[col] > 1)){
                    ++communicableServers;
                }
            }
        }

        return communicableServers;
    }
};