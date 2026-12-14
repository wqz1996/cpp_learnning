/*
 * @lc app=leetcode.cn id=22 lang=cpp
 * @lcpr version=30404
 *
 * [22] 括号生成
 * https://leetcode.cn/problems/generate-parentheses/description/
 */

// @lc code=start
class Solution {
public:
  vector<string> generateParenthesis(int n) {
    backtrack(n, n);
    return res;
  }

private:
  string track = "";
  vector<string> res;
  void backtrack(int left, int right) {
    if (right < left)
      return;
    if (left < 0 || right < 0)
      return;
    if (left == 0 && right == 0) {
      res.push_back(track);
      return;
    }
    track.push_back('(');
    backtrack(left - 1, right);
    track.pop_back();

    track.push_back(')');
    backtrack(left, right - 1);
    track.pop_back();
  }
};
// @lc code=end

/*
// @lcpr case=start
// 3\n
// @lcpr case=end

// @lcpr case=start
// 1\n
// @lcpr case=end

 */
