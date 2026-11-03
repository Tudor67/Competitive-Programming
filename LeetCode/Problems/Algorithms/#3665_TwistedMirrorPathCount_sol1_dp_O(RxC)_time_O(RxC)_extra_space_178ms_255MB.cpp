class Solution {
private:
    int getVal(vector<vector<int>>& dp, int row, int col){
        if(0 <= row && row < (int)dp.size() && 0 <= col && col < (int)dp[0].size()){
            return dp[row][col];
        }
        return 0;
    }

public:
    int uniquePaths(vector<vector<int>>& grid) {
        const int ROWS = grid.size();
        const int COLS = grid[0].size();
        const int MODULO = 1'000'000'007;
        const int EMPTY_CELL = 0;
        const int MIRROR_CELL = 1;

        // dpD[row][col]: number of valid paths from (0, 0) to (row, col)
        //                with the ability to move down
        // dpR[row][col]: number of valid paths from (0, 0) to (row, col)
        //                with the ability to move right
        vector<vector<int>> dpD(ROWS, vector<int>(COLS));
        vector<vector<int>> dpR(ROWS, vector<int>(COLS));

        for(int row = 0; row < ROWS; ++row){
            for(int col = 0; col < COLS; ++col){
                if(row == 0 && col == 0){
                    dpD[row][col] = 1;
                    dpR[row][col] = 1;
                }else if(grid[row][col] == EMPTY_CELL){
                    int validPaths = (getVal(dpD, row - 1, col) +
                                      getVal(dpR, row, col - 1)) % MODULO;
                    dpD[row][col] = validPaths;
                    dpR[row][col] = validPaths;
                }else{
                    dpD[row][col] = getVal(dpR, row, col - 1);
                    dpR[row][col] = getVal(dpD, row - 1, col);
                }
            }
        }

        return dpD[ROWS - 1][COLS - 1];
    }
};