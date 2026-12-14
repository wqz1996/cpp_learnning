/*
 * @lc app=leetcode.cn id=51 lang=cpp
 * @lcpr version=30404
 *
 * [51] N 皇后
 * https://leetcode.cn/problems/n-queens/description/
 */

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
