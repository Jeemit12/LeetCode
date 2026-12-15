/*
You are given a O-indexed m x n binary matrix land where a ø represents a hectare of forested land and a 1 represents a hectare of farmland.
To keep the land organized, there are designated rectangular areas of hectares that consist entirely of farmland. These rectangular areas are called groups.
No two groups are adjacent, meaning farmland in one group is not four-directionally adjacent to another farmland in a different group.
land can be represented by a coordinate system where the top left corner of land is (0, 0) and the bottom right corner of land is (m-1, n-1). Find the coordinates of the top left and bottom right corner of each group of farmland. A group of farmland with a top left corner at (r1, C1) and a bottom right corner at (r2, C2) is represented by the 4-length array [r1, C1, r2, C21.
Return a 2D array containing the 4-length arrays described above for each group of farmland in land. If there are no groups of farmland, return an empty array.
You may return the answer in any order.
*/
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
