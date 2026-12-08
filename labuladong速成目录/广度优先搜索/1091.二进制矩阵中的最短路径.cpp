/*
 * @lc app=leetcode.cn id=1091 lang=cpp
 * @lcpr version=30404
 *
 * [1091] 二进制矩阵中的最短路径
 * https://leetcode.cn/problems/shortest-path-in-binary-matrix/description/
 */

#include <iostream> // cout：main 中打印测试结果
#include <queue>    // queue：shortestPathBinaryMatrix 中 BFS 队列
#include <string>   // string：main 中 runTest 的用例描述
#include <utility>  // pair：shortestPathBinaryMatrix 中坐标及方向数组
#include <vector>   // vector：shortestPathBinaryMatrix 的参数 grid、visited 数组
using namespace std;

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

// 打印矩阵
void printGrid(const vector<vector<int>> &grid) {
  cout << "[";
  for (size_t i = 0; i < grid.size(); i++) {
    cout << "[";
    for (size_t j = 0; j < grid[i].size(); j++) {
      cout << grid[i][j] << (j + 1 < grid[i].size() ? "," : "");
    }
    cout << "]" << (i + 1 < grid.size() ? "," : "");
  }
  cout << "]";
}

void runTest(const string &desc, vector<vector<int>> grid, int expected) {
  cout << desc << endl;
  cout << "  输入: grid = ";
  printGrid(grid);
  cout << endl;
  Solution s;
  int res = s.shortestPathBinaryMatrix(grid);
  cout << "  期望: " << expected << "，实际: " << res << " -> "
       << (res == expected ? "PASS" : "FAIL") << endl
       << endl;
}

int main() {
  // 用例1（正常情况）：2x2 矩阵，沿对角线 (0,0)->(1,1)，路径长度为 2
  runTest("用例1【正常】对角线通路", {{0, 1}, {1, 0}}, 2);

  // 用例2（正常情况）：3x3 矩阵，路径 (0,0)->(0,1)->(1,2)->(2,2)，需经过 4 个单元格
  runTest("用例2【正常】存在通路", {{0, 0, 0}, {1, 1, 0}, {1, 1, 0}}, 4);

  // 用例3（边界）：起点 grid[0][0] 为 1，直接无法出发，返回 -1
  runTest("用例3【边界】起点被阻塞", {{1, 0, 0}, {1, 1, 0}, {1, 1, 0}}, -1);
  return 0;
}
