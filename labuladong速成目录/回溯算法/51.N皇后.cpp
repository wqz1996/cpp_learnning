/*
 * @lc app=leetcode.cn id=51 lang=cpp
 * @lcpr version=30404
 *
 * [51] N 皇后
 * https://leetcode.cn/problems/n-queens/description/
 */

#include <algorithm> // sort：runTest 中归一化棋盘方案的输出顺序
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string：solveNQueens、backtrack、isVaild 中表示棋盘行
#include <vector>    // vector：solveNQueens、backtrack、isVaild 中保存棋盘和方案
using namespace std;

// @lc code=start
class Solution {
public:
  vector<vector<string>> solveNQueens(int n) {
    vector<string> board(n, string(n, '.'));
    backtrack(board, 0);
    return res;
  }

private:
  vector<vector<string>> res;

  void backtrack(vector<string> &board, int r) {
    int n = board.size();
    if (r == n) {
      res.push_back(board);
      return;
    }

    for (int i = 0; i < n; i++) {
      if (!isVaild(board, r, i))
        continue;
      board[r][i] = 'Q';
      backtrack(board, r + 1);
      board[r][i] = '.';
    }
  }
  bool isVaild(vector<string> &board, int r, int c) {
    int n = board.size();
    //检查这一列是否存在Q
    for (int i = 0; i < n; i++) {
      if (board[i][c] == 'Q')
        return false;
    }
    // 检查右上角是否存在Q
    for (int i = r - 1, j = c + 1; i >= 0 && j < n; i--, j++) {
      if (board[i][j] == 'Q')
        return false;
    }
    // 检查左上角是否存在Q
    for (int i = r - 1, j = c - 1; i >= 0 && j >= 0; i--, j--) {
      if (board[i][j] == 'Q')
        return false;
    }
    return true;
  }
};
// @lc code=end

/*
// @lcpr case=start
// 4\n
// @lcpr case=end

// @lcpr case=start
// 1\n
// @lcpr case=end

 */

void printValue(const string &value) {
  cout << '"' << value << '"';
}

template <typename Value>
void printValue(const vector<Value> &values) {
  cout << "[";
  bool first = true;
  for (const auto &value : values) {
    if (!first)
      cout << ",";
    first = false;
    printValue(value);
  }
  cout << "]";
}

bool runTest(const string &desc, int count, vector<vector<string>> expected) {
  cout << desc << "\n  输入: n = " << count << endl;
  Solution solution{};
  auto result = solution.solveNQueens(count);
  sort(result.begin(), result.end());
  sort(expected.begin(), expected.end());
  cout << "  期望: ";
  printValue(expected);
  cout << "，实际: ";
  printValue(result);
  bool passed = result == expected;
  cout << " -> " << (passed ? "PASS" : "FAIL") << endl << endl;
  return passed;
}

int main() {
  bool passed = true;
  // 用例1（正常情况）：4 皇后有两种方案，皇后列分别为 [1,3,0,2] 和 [2,0,3,1]
  passed = runTest("用例1【正常】四皇后", 4,
                   {{".Q..", "...Q", "Q...", "..Q."},
                    {"..Q.", "Q...", "...Q", ".Q.."}}) && passed;

  // 用例2（边界）：1x1 棋盘只有放置一个 Q 的方案
  passed = runTest("用例2【边界】一皇后", 1, {{"Q"}}) && passed;
  return passed ? 0 : 1;
}
