/*
 * @lc app=leetcode.cn id=46 lang=cpp
 * @lcpr version=30404
 *
 * [46] 全排列
 * https://leetcode.cn/problems/permutations/description/
 */

#include <algorithm> // sort：runTest 中归一化排列方案的输出顺序
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string：runTest 中的用例描述
#include <vector>    // vector：permute、backtrack 中保存输入、访问标记与排列
using namespace std;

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
  auto result = solution.permute(nums);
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
  // 用例1（正常情况）：三个不同元素共有 3!=6 种排列，每种排列的内部顺序必须保留
  passed = runTest("用例1【正常】三个元素的全排列", {1, 2, 3},
                   {{1, 2, 3}, {1, 3, 2}, {2, 1, 3},
                    {2, 3, 1}, {3, 1, 2}, {3, 2, 1}}) && passed;

  // 用例2（正常情况）：两个不同元素共有 2!=2 种排列
  passed = runTest("用例2【正常】两个元素的全排列", {0, 1},
                   {{0, 1}, {1, 0}}) && passed;

  // 用例3（边界）：单元素只有它自身一种排列
  passed = runTest("用例3【边界】单元素", {1}, {{1}}) && passed;
  return passed ? 0 : 1;
}
