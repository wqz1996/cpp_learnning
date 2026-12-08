/*
 * @lc app=leetcode.cn id=1091 lang=cpp
 * @lcpr version=30404
 *
 * [1091] 二进制矩阵中的最短路径
 * https://leetcode.cn/problems/shortest-path-in-binary-matrix/description/
 */

// @lc code=start
class Solution {
public:
  int shortestPathBinaryMatrix(vector<vector<int>> &grid) {
    if (grid.empty()) {
      return -1;
    }

    int m = grid.size(), n = grid[0].size();
    if (grid[0][0] == 1 || grid[m - 1][n - 1] == 1)
      return -1;
    vector<vector<bool>> visited(m, vector<bool>(n, false));
    queue<pair<int, int>> q;
    q.push({0, 0});
    visited[0][0] = true;
    int path = 1;
    vector<pair<int, int>> direct{{0, 1},   {1, 0}, {0, -1}, {-1, 0},
                                  {-1, -1}, {1, 1}, {-1, 1}, {1, -1}};
    while (!q.empty()) {
      int sz = q.size();
      for (int i = 0; i < sz; i++) {
        pair<int, int> cur = q.front();
        q.pop();
        int x = cur.first;
        int y = cur.second;
        if (x == m - 1 && y == n - 1) {
          return path;
        }
        for (int j = 0; j < 8; j++) {
          int nextx = x + direct[j].first;
          int nexty = y + direct[j].second;
          if (nextx >= 0 && nextx < m && nexty >= 0 && nexty < n &&
              !visited[nextx][nexty] && grid[nextx][nexty] != 1) {
            visited[nextx][nexty] = true;
            q.push({nextx, nexty});
          }
        }
      }
      path++;
    }
    return -1;
  }
};
// @lc code=end

/*
// @lcpr case=start
// [[0,1],[1,0]]\n
// @lcpr case=end

// @lcpr case=start
// [[0,0,0],[1,1,0],[1,1,0]]\n
// @lcpr case=end

// @lcpr case=start
// [[1,0,0],[1,1,0],[1,1,0]]\n
// @lcpr case=end

 */
