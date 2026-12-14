/*
 * @lc app=leetcode.cn id=78 lang=cpp
 * @lcpr version=30404
 *
 * [78] 子集
 * https://leetcode.cn/problems/subsets/description/
 * 无重复不可复选
 */

// @lc code=start
class Solution {
private:
  vector<vector<int>> res;
  vector<int> track;
  void backtrack(vector<int> &nums, int idx) {
    res.push_back(track);
    if (idx == nums.size()) // 这个可以不判断，因为下面的for循环会自动不执行
      return;
    for (int i = idx; i < nums.size(); i++) {
      track.push_back(nums[i]);
      backtrack(nums, i + 1);
      track.pop_back();
    }
  }

public:
  vector<vector<int>> subsets(vector<int> &nums) {
    backtrack(nums, 0);
    return res;
  }
};
// @lc code=end

/*
// @lcpr case=start
// [1,2,3]\n
// @lcpr case=end

// @lcpr case=start
// [0]\n
// @lcpr case=end

 */
