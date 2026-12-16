/*
 * @lc app=leetcode.cn id=90 lang=cpp
 * @lcpr version=30404
 *
 * [90] 子集 II
 * https://leetcode.cn/problems/subsets-ii/description/
 */

#include <algorithm> // sort：subsetsWithDup 中排序输入，runTest 中排序结果
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string：runTest 中的用例描述
#include <vector>    // vector：subsetsWithDup、backtrack 中保存输入和子集
using namespace std;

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
  auto result = solution.subsetsWithDup(nums);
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
  // 用例1（正常情况）：1 有选或不选两种选择，2 可选零到两个，去重后共 2*3=6 个子集
  passed = runTest("用例1【正常】含重复元素的子集", {1, 2, 2},
                   {{}, {1}, {2}, {1, 2}, {2, 2}, {1, 2, 2}}) && passed;

  // 用例2（边界）：单元素 0 的子集只有空集与包含 0 的集合
  passed = runTest("用例2【边界】单元素", {0}, {{}, {0}}) && passed;
  return passed ? 0 : 1;
}
