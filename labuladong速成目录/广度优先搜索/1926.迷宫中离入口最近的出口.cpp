/*
 * @lc app=leetcode.cn id=1926 lang=cpp
 * @lcpr version=30404
 *
 * [1926] 迷宫中离入口最近的出口
 * https://leetcode.cn/problems/nearest-exit-from-entrance-in-maze/description/
 */

#include <iostream> // cout：main 中打印测试结果
#include <queue>    // queue：nearestExit 中 BFS 队列
#include <string>   // string：main 中 runTest 的用例描述
#include <utility>  // pair：nearestExit、getNeibors 中的坐标
#include <vector>   // vector：nearestExit 参数、visited、getNeibors 返回值
using namespace std;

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

// 打印迷宫
void printMaze(const vector<vector<char>> &maze) {
  cout << "[";
  for (size_t i = 0; i < maze.size(); i++) {
    cout << "[";
    for (size_t j = 0; j < maze[i].size(); j++) {
      cout << "'" << maze[i][j] << "'" << (j + 1 < maze[i].size() ? "," : "");
    }
    cout << "]" << (i + 1 < maze.size() ? "," : "");
  }
  cout << "]";
}

void runTest(const string &desc, vector<vector<char>> maze,
             vector<int> entrance, int expected) {
  cout << desc << endl;
  cout << "  输入: maze = ";
  printMaze(maze);
  cout << ", entrance = [" << entrance[0] << "," << entrance[1] << "]"
       << endl;
  Solution s;
  int res = s.nearestExit(maze, entrance);
  cout << "  期望: " << expected << "，实际: " << res << " -> "
       << (res == expected ? "PASS" : "FAIL") << endl
       << endl;
}

int main() {
  // 用例1（正常情况）：入口 (1,2)，向上走 1 步到达边界 (0,2)
  runTest("用例1【正常】一步到达出口",
          {{'+', '+', '.', '+'}, {'.', '.', '.', '+'}, {'+', '+', '+', '.'}},
          {1, 2}, 1);

  // 用例2（边界）：入口 (1,0) 本身在边界上，但入口不算出口，需走到 (1,2)，共 2 步
  runTest("用例2【边界】入口位于边界，入口不算出口",
          {{'+', '+', '+'}, {'.', '.', '.'}, {'+', '+', '+'}}, {1, 0}, 2);

  // 用例3（边界）：1x2 迷宫，唯一的空格就是入口，没有其他出口，返回 -1
  runTest("用例3【边界】无可用出口", {{'.', '+'}}, {0, 0}, -1);
  return 0;
}
