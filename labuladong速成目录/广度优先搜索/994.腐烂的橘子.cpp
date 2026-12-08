/*
 * @lc app=leetcode.cn id=994 lang=cpp
 * @lcpr version=30404
 *
 * [994] 腐烂的橘子
 * https://leetcode.cn/problems/rotting-oranges/description/
 */

#include <iostream> // cout：main 中打印测试结果
#include <queue>    // queue：orangesRotting 中多源 BFS 队列
#include <string>   // string：main 中 runTest 的用例描述
#include <utility>  // pair：orangesRotting 中坐标及方向数组 dir
#include <vector>   // vector：orangesRotting 参数 grid、方向数组 dir
using namespace std;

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

void runTest(const string &desc, vector<vector<int>> grid, int expected) {
  cout << desc << endl;
  cout << "  输入: grid = [";
  for (size_t i = 0; i < grid.size(); i++) {
    cout << "[";
    for (size_t j = 0; j < grid[i].size(); j++) {
      cout << grid[i][j] << (j + 1 < grid[i].size() ? "," : "");
    }
    cout << "]" << (i + 1 < grid.size() ? "," : "");
  }
  cout << "]" << endl;
  Solution s;
  int res = s.orangesRotting(grid);
  cout << "  期望: " << expected << "，实际: " << res << " -> "
       << (res == expected ? "PASS" : "FAIL") << endl
       << endl;
}

int main() {
  // 用例1（正常情况）：4 分钟后所有新鲜橘子都腐烂
  runTest("用例1【正常】全部腐烂", {{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}, 4);

  // 用例2（边界）：左下角的新鲜橘子被隔离，永远不会腐烂，返回 -1
  runTest("用例2【边界】存在无法腐烂的橘子", {{2, 1, 1}, {0, 1, 1}, {1, 0, 1}},
          -1);

  // 用例3（边界）：一开始就没有新鲜橘子，返回 0
  runTest("用例3【边界】没有新鲜橘子", {{0, 2}}, 0);
  return 0;
}
