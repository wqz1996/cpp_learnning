
/*
 * @lc app=leetcode.cn id=40 lang=cpp
 * @lcpr version=30404
 *
 * [40] 组合总和 II
 * https://leetcode.cn/problems/combination-sum-ii/description/
 */

// @lc code=start
class Solution {
private:
  vector<vector<int>> res;
  vector<int> track;
  int tracksum;
  void backtrack(vector<int> &candidates, int target, int idx) {
    if (tracksum == target) {
      res.push_back(track);
      return;
    }
    if (tracksum > target)
      return;
    for (int i = idx; i < candidates.size(); i++) {
      if (i > idx && candidates[i] == candidates[i - 1])
        continue;
      track.push_back(candidates[i]);
      tracksum += candidates[i];
      backtrack(candidates, target, i + 1);
      tracksum -= candidates[i];
      track.pop_back();
    }
  }

public:
  vector<vector<int>> combinationSum2(vector<int> &candidates, int target) {
    sort(candidates.begin(), candidates.end());
    backtrack(candidates, target, 0);
    return res;
  }
};
// @lc code=end

/*
// @lcpr case=start
// [10,1,2,7,6,1,5]\n8\n
// @lcpr case=end

// @lcpr case=start
// [2,5,2,1,2]\n5\n
// @lcpr case=end

 */
