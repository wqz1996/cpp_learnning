/*
 * @lc app=leetcode.cn id=78 lang=cpp
 * @lcpr version=30404
 *
 * [78] 子集
 * https://leetcode.cn/problems/subsets/description/
 * 无重复不可复选
 */

#include <algorithm> // sort：runTest 中归一化子集的输出顺序
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string：runTest 中的用例描述
#include <vector>    // vector：subsets、backtrack 中保存输入和子集
using namespace std;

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
  auto result = solution.subsets(nums);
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
  // 用例1（正常情况）：三个元素各有选或不选两种选择，共 2^3=8 个子集，包含空集
  passed = runTest("用例1【正常】三个元素的子集", {1, 2, 3},
                   {{}, {1}, {2}, {3}, {1, 2}, {1, 3}, {2, 3}, {1, 2, 3}}) && passed;

  // 用例2（边界）：单元素 0 的子集只有空集与包含 0 的集合
  passed = runTest("用例2【边界】单元素", {0}, {{}, {0}}) && passed;
  return passed ? 0 : 1;
}
