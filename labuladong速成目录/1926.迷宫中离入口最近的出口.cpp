/*
 * @lc app=leetcode.cn id=1926 lang=cpp
 * @lcpr version=30404
 *
 * [1926] 迷宫中离入口最近的出口
 * https://leetcode.cn/problems/nearest-exit-from-entrance-in-maze/description/
 */

// @lc code=start
class Solution {
public:
  int nearestExit(vector<vector<char>> &maze, vector<int> &entrance) {
    if (maze.empty())
      return -1;
    m = maze.size();
    n = maze[0].size();
    visited = vector<vector<bool>>(m, vector<bool>(n, false));
    visited[entrance[0]][entrance[1]] = true;
    for (int i = 0; i < m; i++) {
      for (int j = 0; j < n; j++) {
        if (maze[i][j] == '+')
          visited[i][j] = true;
      }
    }
    int step = 0;
    queue<pair<int, int>> q;
    q.push({entrance[0], entrance[1]});
    while (!q.empty()) {
      int sz = q.size();
      for (int i = 0; i < sz; i++) {
        pair<int, int> cur = q.front();
        q.pop();
        int curx = cur.first;
        int cury = cur.second;
        if ((curx == 0 || curx == m - 1 || cury == 0 || cury == n - 1) &&
            !(curx == entrance[0] && cury == entrance[1])) {
          return step;
        }
        for (pair<int, int> &neibor : getNeibors(maze, curx, cury)) {
          q.push({neibor.first, neibor.second});
          visited[neibor.first][neibor.second] = true;
        }
      }
      step++;
    }

    return -1;
  }

private:
  int m, n;
  vector<vector<bool>> visited;
  vector<pair<int, int>> getNeibors(const vector<vector<char>> &maze, int row,
                                    int col) {
    vector<pair<int, int>> neibors;
    vector<pair<int, int>> direct{
        {0, 1}, {1, 0}, {-1, 0}, {0, -1}}; // 右，下，上，左
    for (int i = 0; i < 4; i++) {
      int x = direct[i].first;
      int y = direct[i].second;
      int nextx = row + x;
      int nexty = col + y;
      if (nextx >= 0 && nextx < m && nexty >= 0 && nexty < n &&
          !visited[nextx][nexty]) {
        neibors.push_back({nextx, nexty});
      }
    }
    return neibors;
  }
};
// @lc code=end

/*
// @lcpr case=start
// [["+","+",".","+"],[".",".",".","+"],["+","+","+","."]]\n[1,2]\n
// @lcpr case=end

// @lcpr case=start
// [["+","+","+"],[".",".","."],["+","+","+"]]\n[1,0]\n
// @lcpr case=end

// @lcpr case=start
// [[".","+"]]\n[0,0]\n
// @lcpr case=end

 */
