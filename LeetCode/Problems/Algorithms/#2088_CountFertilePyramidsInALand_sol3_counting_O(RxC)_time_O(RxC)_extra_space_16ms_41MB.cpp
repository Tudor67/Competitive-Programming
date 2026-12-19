class Solution {
private:
    int countPyramidalPlots(vector<vector<int>>& grid){
        const int ROWS = grid.size();
        const int COLS = grid[0].size();

        int pyramidalPlots = 0;
        vector<int> heights(COLS);

        for(int row = 0; row < ROWS; ++row){
            for(int col = 0; col < COLS; ++col){
                if(grid[row][col] == 1){
                    heights[col] += 1;
                }else{
                    heights[col] = 0;
                }
            }

            for(int col = 0; col < COLS; ++col){
                heights[col] = min(heights[col], col + 1);
                if(col >= 1){
                    heights[col] = min(heights[col], heights[col - 1] + 1);
                }
            }

            for(int col = COLS - 1; col >= 0; --col){
                heights[col] = min(heights[col], COLS - col);
                if(col + 1 < COLS){
                    heights[col] = min(heights[col], heights[col + 1] + 1);
                }
            }

            for(int col = 0; col < COLS; ++col){
                pyramidalPlots += max(0, heights[col] - 1);
            }
        }

        return pyramidalPlots;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        const int ROWS = grid.size();
        const int COLS = grid[0].size();

        vector<vector<int>> inverseGrid = grid;
        for(int col = 0; col < COLS; ++col){
            for(int row1 = 0, row2 = ROWS - 1; row1 < row2; ++row1, --row2){
                swap(inverseGrid[row1][col], inverseGrid[row2][col]);
            }
        }

        return countPyramidalPlots(grid) +
               countPyramidalPlots(inverseGrid);
    }
};