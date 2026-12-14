/*
 * @lc app=leetcode.cn id=77 lang=cpp
 * @lcpr version=30404
 *
 * [77] 组合
 * https://leetcode.cn/problems/combinations/description/
 */

// @lc code=start
class Solution {
  vector<vector<int>> res;
  vector<int> track;
  void backtrack(int n, int idx, int k) {
    if (k == track.size()) {
      res.push_back(track);
      return;
    }

    for (int i = idx; i <= n; i++) {
      track.push_back(i);
      backtrack(n, i + 1, k);
      track.pop_back();
    }
  }

public:
  vector<vector<int>> combine(int n, int k) {
    // 要求是给定n，数组为[1...n],因此这里开始为1，
    // 在backtrack里面遍历结束条件是i<=n
    backtrack(n, 1, k);
    return res;
  }
};
// @lc code=end

/*
// @lcpr case=start
// 4\n2\n
// @lcpr case=end

// @lcpr case=start
// 1\n1\n
// @lcpr case=end

 */
