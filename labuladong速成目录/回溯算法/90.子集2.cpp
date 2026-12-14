/*
 * @lc app=leetcode.cn id=90 lang=cpp
 * @lcpr version=30404
 *
 * [90] 子集 II
 * https://leetcode.cn/problems/subsets-ii/description/
 */

// @lc code=start
class Solution {
private:
  vector<vector<int>> res;
  vector<int> track;
  void backtrack(vector<int> &nums, int idx) {
    res.push_back(track);
    if (idx == nums.size())
      return;
    for (int i = idx; i < nums.size(); i++) {
      if (i > idx && nums[i] == nums[i - 1]) {
        continue;
      }
      track.push_back(nums[i]);
      backtrack(nums, i + 1);
      track.pop_back();
    }
  }

public:
  vector<vector<int>> subsetsWithDup(vector<int> &nums) {
    // 去重需要将相同元素都放到一起，所以先排序
    sort(nums.begin(), nums.end());
    backtrack(nums, 0);
    return res;
  }
};
// @lc code=end

/*
// @lcpr case=start
// [1,2,2]\n
// @lcpr case=end

// @lcpr case=start
// [0]\n
// @lcpr case=end

 */
