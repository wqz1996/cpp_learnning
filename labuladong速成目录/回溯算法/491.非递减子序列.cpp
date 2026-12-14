/*
 * @lc app=leetcode.cn id=491 lang=cpp
 * @lcpr version=30404
 *
 * [491] 非递减子序列
 * https://leetcode.cn/problems/non-decreasing-subsequences/description/
 */

// @lc code=start
class Solution {
public:
  vector<vector<int>> findSubsequences(vector<int> &nums) {
    backtrack(nums, 0);
    return res;
  }

private:
  vector<vector<int>> res;
  vector<int> track;
  void backtrack(vector<int> &nums, int idx) {
    if (track.size() >= 2) {
      res.push_back(track); // 这里不要return，收集所有长度大于2的子串
    }
    unordered_set<int> used;
    for (int i = idx; i < nums.size(); i++) {
      if (used.count(nums[i]))
        continue;
      if (!track.empty() && track.back() > nums[i])
        continue;
      track.push_back(nums[i]);
      used.insert(nums[i]);
      backtrack(nums, i + 1);
      track.pop_back();
    }
  }
};
// @lc code=end

/*
// @lcpr case=start
// [4,6,7,7]\n
// @lcpr case=end

// @lcpr case=start
// [4,4,3,2,1]\n
// @lcpr case=end

 */
