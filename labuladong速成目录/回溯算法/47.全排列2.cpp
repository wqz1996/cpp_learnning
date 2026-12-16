/*
 * @lc app=leetcode.cn id=47 lang=cpp
 * @lcpr version=30404
 *
 * [47] 全排列 II
 * https://leetcode.cn/problems/permutations-ii/description/
 */

#include <algorithm> // sort：permuteUnique 中排序输入，runTest 中排序结果
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <list>      // list：backtrack2 中保存排列路径
#include <string>    // string：runTest 中的用例描述
#include <vector>    // vector：permuteUnique、backtrack、backtrack2 中保存输入和排列
using namespace std;

// @lc code=start
class Solution {
public:
  vector<vector<int>> permuteUnique(vector<int> &nums) {
    sort(nums.begin(), nums.end());
    used = vector<bool>(nums.size(), false);
    backtrack(nums);
    return res;
  }

private:
  //方法1
  vector<vector<int>> res;
  vector<bool> used;
  vector<int> track;
  void backtrack(vector<int> &nums) {
    if (track.size() == nums.size()) {
      res.push_back(track);
      return;
    }
    for (int i = 0; i < nums.size(); i++) {
      if (used[i])
        continue;
      /**
       * !used[i-1]
       * 的含义是，前一个相同的元素没用过的情况下要跳过，
       * 保证相同元素前一个必须用过以后才会继续展开遍历，
       * 这样可以保证相同元素的调用是按照顺序来的，不会重复选择。
       */
      if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1])
        continue;
      track.push_back(nums[i]);
      used[i] = true;
      backtrack(nums);
      track.pop_back();
      used[i] = false;
    }
  }
  /**
   * @brief
   * 方法2
   * 记录上一个路径遍历的值，当前与上一个相同时直接剪枝
   */

  void backtrack2(vector<int> &nums, list<int> &track) {
    if (track.size() == nums.size()) {
      res.push_back(vector<int>(track.begin(), track.end()));
      return;
    }

    // 记录之前树枝上元素的值
    // 题目说 -10 <= nums[i] <= 10，所以初始化为特殊值
    int prevNum = -666;
    for (int i = 0; i < nums.size(); i++) {
      // 排除不合法的选择
      if (used[i]) {
        continue;
      }
      // 当前访问与上一个访问值相同直接剪枝
      if (nums[i] == prevNum) {
        continue;
      }

      track.push_back(nums[i]);
      used[i] = true;
      // 记录这条树枝上的值
      prevNum = nums[i];

      backtrack2(nums, track);

      track.pop_back();
      used[i] = false;
    }
  }
};
// @lc code=end

/*
// @lcpr case=start
// [1,1,2]\n
// @lcpr case=end

// @lcpr case=start
// [1,2,3]\n
// @lcpr case=end

 */

void printValue(int value) {
  cout << value;
}

template <typename Value>
void printValue(const vector<Value> &values) {
  cout << "[";
  bool first = true;
  for (const auto &value : values) {
    if (!first)
      cout << ",";
    first = false;
    printValue(value);
  }
  cout << "]";
}

bool runTest(const string &desc, vector<int> nums, vector<vector<int>> expected) {
  cout << desc << "\n  输入: nums = ";
  printValue(nums);
  cout << endl;
  Solution solution{};
  auto result = solution.permuteUnique(nums);
  sort(result.begin(), result.end());
  sort(expected.begin(), expected.end());
  cout << "  期望: ";
  printValue(expected);
  cout << "，实际: ";
  printValue(result);
  bool passed = result == expected;
  cout << " -> " << (passed ? "PASS" : "FAIL") << endl << endl;
  return passed;
}

int main() {
  bool passed = true;
  // 用例1（正常情况）：两个 1 相同，唯一排列数为 3!/2!=3，不能重复输出
  passed = runTest("用例1【正常】含重复元素", {1, 1, 2},
                   {{1, 1, 2}, {1, 2, 1}, {2, 1, 1}}) && passed;

  // 用例2（正常情况）：三个元素互不相同，共有六种不同排列
  passed = runTest("用例2【正常】无重复元素", {1, 2, 3},
                   {{1, 2, 3}, {1, 3, 2}, {2, 1, 3},
                    {2, 3, 1}, {3, 1, 2}, {3, 2, 1}}) && passed;
  return passed ? 0 : 1;
}
