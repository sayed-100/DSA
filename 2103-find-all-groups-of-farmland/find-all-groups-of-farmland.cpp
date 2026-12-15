// class Solution {
// public:
//     vector<vector<int>> findFarmland(vector<vector<int>>& land) {
//         int m = land.size(), n = land[0].size();
//         vector<vector<int>> ans;

//         for (int i = 0; i < m; i++) {
//             for (int j = 0; j < n; j++) {
//                 if (land[i][j] == 0
//                         || (i > 0 && land[i - 1][j] == 1)
//                         || (j > 0 && land[i][j - 1] == 1)) {
//                     continue;
//                 }

//                 int r = i, c = j;
//                 while (r + 1 < m && land[r + 1][j] == 1) r++;
//                 while (c + 1 < n && land[i][c + 1] == 1) c++;

//                 ans.push_back({i, j, r, c});
//             }
//         }

//         return ans;
//     }
// };
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<bool>> visited(land.size(), vector<bool>(land[0].size(), false));
        vector<vector<int>> ans;
        for (int row1 = 0; row1 < land.size(); row1++) {
            for (int col1 = 0; col1 < land[0].size(); col1++) {
                if (land[row1][col1] && !visited[row1][col1]) {
                    int row2 = 0, col2 = 0;
                    DFS(land, visited, row1, col1, row2, col2);
                    ans.push_back({row1, col1, row2, col2});
                }
            }
        }
        
        return ans;
    }

private:
    // The four directions in which traversal will be done.
    int dirs[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};
    // Returns true if the coordinate is within the boundary of the matrix.
    bool isWithinFarm(int x, int y, int N, int M) {
        return x >= 0 && x < N && y >= 0 && y < M;
    }
    
    void DFS(vector<vector<int>>& land, vector<vector<bool>>& visited, int x, int y, int& row2,
        int& col2) {
        visited[x][y] = true;
        // Maximum x and y for the bottom right cell.
        row2 = max(row2, x); col2 = max(col2, y);
        
        for (auto dir : dirs) {
            // Neighbor cell coordinates.
            int newX = x + dir[0], newY = y + dir[1];
            // If the neighbor is within the matrix and is a farmland cell and is not visited yet.
            if (isWithinFarm(newX, newY, land.size(), land[0].size()) && !visited[newX][newY]
                    && land[newX][newY]) {
                DFS(land, visited, newX, newY, row2, col2);
            }
        }
    }    
};