/*
 * @lc app=leetcode.cn id=37 lang=cpp
 * @lcpr version=30404
 *
 * [37] 解数独
 * https://leetcode.cn/problems/sudoku-solver/description/
 */

#include <iostream> // cout：runTest、printValue 中打印数独棋盘及测试结果
#include <string>   // string：runTest 中的用例描述
#include <vector>   // vector：solveSudoku、backtrack、isValid 中保存数独棋盘
using namespace std;

// @lc code=start
class Solution {
private:
  bool found = false;
  vector<vector<char>> res;

public:
  void solveSudoku(vector<vector<char>> &board) { backtrack(board, 0); }
  void backtrack(vector<vector<char>> &board, int idx) {
    int m = 9, n = 9;
    int i = idx / n, j = idx % n;
    if (found) {
      return;
    }
    if (idx == m * n) {
      found = true;
      return;
    }
    if (board[i][j] != '.') {
      backtrack(board, idx + 1);
      return;
    }
    for (char c = '1'; c <= '9'; c++) {
      if (!isValid(board, i, j, c))
        continue;
      board[i][j] = c;
      backtrack(board, idx + 1);
      if (found)
        return;
      board[i][j] = '.';
    }
  }

  bool isValid(vector<vector<char>> &board, int r, int c, char num) {
    for (int i = 0; i < 9; i++) {
      if (board[r][i] == num)
        return false;
      if (board[i][c] == num)
        return false;
      if (board[r / 3 * 3 + i / 3][c / 3 * 3 + i % 3] == num)
        return false;
    }
    return true;
  }
};
// @lc code=end

/*
// @lcpr case=start
//
[["5","3",".",".","7",".",".",".","."],["6",".",".","1","9","5",".",".","."],[".","9","8",".",".",".",".","6","."],["8",".",".",".","6",".",".",".","3"],["4",".",".","8",".","3",".",".","1"],["7",".",".",".","2",".",".",".","6"],[".","6",".",".",".",".","2","8","."],[".",".",".","4","1","9",".",".","5"],[".",".",".",".","8",".",".","7","9"]]\n
// @lcpr case=end

 */

void printValue(char value) {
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

bool runTest(const string &desc, vector<vector<char>> board,
             const vector<vector<char>> &expected) {
  cout << desc << "\n  输入: board = ";
  printValue(board);
  cout << endl;
  Solution solution{};
  solution.solveSudoku(board);
  cout << "  期望: ";
  printValue(expected);
  cout << "，实际: ";
  printValue(board);
  bool passed = board == expected;
  cout << " -> " << (passed ? "PASS" : "FAIL") << endl << endl;
  return passed;
}

int main() {
  // 用例1（正常情况）：按行、列和九宫格不能重复的约束填空，比较唯一解的全部 81 个格子
  bool passed = runTest(
      "用例1【正常】求解标准数独",
      {{'5', '3', '.', '.', '7', '.', '.', '.', '.'},
       {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
       {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
       {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
       {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
       {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
       {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
       {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
       {'.', '.', '.', '.', '8', '.', '.', '7', '9'}},
      {{'5', '3', '4', '6', '7', '8', '9', '1', '2'},
       {'6', '7', '2', '1', '9', '5', '3', '4', '8'},
       {'1', '9', '8', '3', '4', '2', '5', '6', '7'},
       {'8', '5', '9', '7', '6', '1', '4', '2', '3'},
       {'4', '2', '6', '8', '5', '3', '7', '9', '1'},
       {'7', '1', '3', '9', '2', '4', '8', '5', '6'},
       {'9', '6', '1', '5', '3', '7', '2', '8', '4'},
       {'2', '8', '7', '4', '1', '9', '6', '3', '5'},
       {'3', '4', '5', '2', '8', '6', '1', '7', '9'}});
  return passed ? 0 : 1;
}
