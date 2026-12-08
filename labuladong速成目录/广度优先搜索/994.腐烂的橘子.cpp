/*
 * @lc app=leetcode.cn id=994 lang=cpp
 * @lcpr version=30404
 *
 * [994] 腐烂的橘子
 * https://leetcode.cn/problems/rotting-oranges/description/
 */

// @lc code=start
class Solution {
public:
  int orangesRotting(vector<vector<int>> &grid) {
    int minPath = 0;
    queue<pair<int, int>> q;
    int m = grid.size(), n = grid[0].size();
    // 将所有腐败的橘子都作为起点
    for (int i = 0; i < m; i++) {
      for (int j = 0; j < n; j++) {
        if (grid[i][j] == 2) {
          q.push({i, j});
        }
      }
    }
    vector<pair<int, int>> dir = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    while (!q.empty()) {
      int sz = q.size();
      for (int i = 0; i < sz; i++) {
        pair<int, int> cur = q.front();
        q.pop();
        for (int j = 0; j < 4; j++) {
          int x = cur.first;
          int y = cur.second;
          int nextx = x + dir[j].first;
          int nexty = y + dir[j].second;
          if (nextx >= 0 && nextx < m && nexty >= 0 && nexty < n &&
              grid[nextx][nexty] == 1) {
            grid[nextx][nexty] = 2;
            q.push({nextx, nexty});
          }
        }
      }
      minPath++;
    }
    // 检查最后是否还存在新鲜橘子
    for (int i = 0; i < m; i++) {
      for (int j = 0; j < n; j++) {
        if (grid[i][j] == 1) {
          return -1;
        }
      }
    }
    // minpath记录的是层数，最开始第0分钟也算一层，所以经过的时间要减1
    return minPath == 0 ? 0 : minPath - 1;
  }
};
// @lc code=end

/*
// @lcpr case=start
// [[2,1,1],[1,1,0],[0,1,1]]\n
// @lcpr case=end

// @lcpr case=start
// [[2,1,1],[0,1,1],[1,0,1]]\n
// @lcpr case=end

// @lcpr case=start
// [[0,2]]\n
// @lcpr case=end

 */
