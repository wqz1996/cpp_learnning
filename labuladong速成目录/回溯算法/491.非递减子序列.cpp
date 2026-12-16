/*
 * @lc app=leetcode.cn id=491 lang=cpp
 * @lcpr version=30404
 *
 * [491] 非递减子序列
 * https://leetcode.cn/problems/non-decreasing-subsequences/description/
 */

#include <algorithm>     // sort：runTest 中归一化子序列集合的输出顺序
#include <iostream>      // cout：runTest、printValue 中打印测试结果
#include <string>        // string：runTest 中的用例描述
#include <unordered_set> // unordered_set：backtrack 中记录本层已使用的元素
#include <vector>        // vector：findSubsequences、backtrack 中保存输入和子序列
using namespace std;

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
  auto result = solution.findSubsequences(nums);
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
  // 用例1（正常情况）：保留原数组顺序，去重后共有八个长度至少为 2 的非递减子序列
  passed = runTest("用例1【正常】非递减子序列去重", {4, 6, 7, 7},
                   {{4, 6}, {4, 6, 7}, {4, 6, 7, 7}, {4, 7},
                    {4, 7, 7}, {6, 7}, {6, 7, 7}, {7, 7}}) && passed;

  // 用例2（边界）：后续数字严格递减，只有最前面的两个 4 能组成合法子序列
  passed = runTest("用例2【边界】仅相等元素可组成子序列", {4, 4, 3, 2, 1},
                   {{4, 4}}) && passed;
  return passed ? 0 : 1;
}
