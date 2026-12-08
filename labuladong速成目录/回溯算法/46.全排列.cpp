/*
 * @lc app=leetcode.cn id=46 lang=cpp
 * @lcpr version=30404
 *
 * [46] 全排列
 * https://leetcode.cn/problems/permutations/description/
 */

// @lc code=start
class Solution {
public:
  vector<vector<int>> permute(vector<int> &nums) {
    used = vector<bool>(nums.size(), false);
    backtrack(nums);
    return res;
  }

private:
  vector<vector<int>> res;
  vector<bool> used;
  vector<int> path;
  void backtrack(vector<int> &nums) {
    if (path.size() == nums.size()) {
      res.push_back(vector<int>(path.begin(), path.end()));
      return;
    }

    for (int i = 0; i < nums.size(); i++) {
      if (used[i] == true)
        continue;
      path.push_back(nums[i]);
      used[i] = true;
      backtrack(nums);
      path.pop_back();
      used[i] = false;
    }
  }
};
// @lc code=end

/*
// @lcpr case=start
// [1,2,3]\n
// @lcpr case=end

// @lcpr case=start
// [0,1]\n
// @lcpr case=end

// @lcpr case=start
// [1]\n
// @lcpr case=end

 */
