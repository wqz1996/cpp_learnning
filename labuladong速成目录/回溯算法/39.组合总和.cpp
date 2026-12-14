/*
 * @lc app=leetcode.cn id=39 lang=cpp
 * @lcpr version=30404
 *
 * [39] 组合总和
 * https://leetcode.cn/problems/combination-sum/description/
 */

// @lc code=start
class Solution {
public:
  vector<vector<int>> combinationSum(vector<int> &candidates, int target) {
    tracksum = 0;
    backtrack(candidates, target, 0);
    return res;
  }

private:
  vector<vector<int>> res;
  vector<int> track;
  int tracksum;
  void backtrack(vector<int> &candidates, int target, int start) {
    if (tracksum == target) {
      res.push_back(track);
      return;
    }
    if (tracksum > target)
      return;
    for (int i = start; i < candidates.size(); i++) {
      tracksum += candidates[i];
      track.push_back(candidates[i]);
      backtrack(candidates, target, i); //这里i不+1表示当前元素可以无限复选
      tracksum -= candidates[i];
      track.pop_back();
    }
  }
};
// @lc code=end

/*
// @lcpr case=start
// [2,3,6,7]\n7\n
// @lcpr case=end

// @lcpr case=start
// [2,3,5]\n8\n
// @lcpr case=end

// @lcpr case=start
// [2]\n1\n
// @lcpr case=end

 */
