/*
 * @lc app=leetcode.cn id=37 lang=cpp
 * @lcpr version=30404
 *
 * [37] 解数独
 * https://leetcode.cn/problems/sudoku-solver/description/
 */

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
