/*
 * @lc app=leetcode.cn id=39 lang=cpp
 * @lcpr version=30404
 *
 * [39] 组合总和
 * https://leetcode.cn/problems/combination-sum/description/
 */

#include <algorithm> // sort：runTest 中归一化组合的输出顺序
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string：runTest 中的用例描述
#include <vector>    // vector：combinationSum、backtrack 中保存候选值和组合
using namespace std;

// @lc code=start
class Solution {
public:
  vector<vector<int>> combinationSum(vector<int> &candidates, int target) {
    tracksum = 0;
    backtrack(candidates, target, 0);
    return res;
  }

private:
  vector<vector<int>> res;
  vector<int> track;
  int tracksum;
  void backtrack(vector<int> &candidates, int target, int start) {
    if (tracksum == target) {
      res.push_back(track);
      return;
    }
    if (tracksum > target)
      return;
    for (int i = start; i < candidates.size(); i++) {
      tracksum += candidates[i];
      track.push_back(candidates[i]);
      backtrack(candidates, target, i); //这里i不+1表示当前元素可以无限复选
      tracksum -= candidates[i];
      track.pop_back();
    }
  }
};
// @lc code=end

/*
// @lcpr case=start
// [2,3,6,7]\n7\n
// @lcpr case=end

// @lcpr case=start
// [2,3,5]\n8\n
// @lcpr case=end

// @lcpr case=start
// [2]\n1\n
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

bool runTest(const string &desc, vector<int> candidates, int target,
             vector<vector<int>> expected) {
  cout << desc << "\n  输入: candidates = ";
  printValue(candidates);
  cout << ", target = " << target << endl;
  Solution solution{};
  auto result = solution.combinationSum(candidates, target);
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
  // 用例1（正常情况）：允许复选，7 可以由 2+2+3 或单个 7 得到
  passed = runTest("用例1【正常】复选组成目标值", {2, 3, 6, 7}, 7,
                   {{2, 2, 3}, {7}}) && passed;

  // 用例2（正常情况）：8 的组合为 2+2+2+2、2+3+3 和 3+5
  passed = runTest("用例2【正常】三种组合", {2, 3, 5}, 8,
                   {{2, 2, 2, 2}, {2, 3, 3}, {3, 5}}) && passed;

  // 用例3（边界）：唯一候选值 2 大于目标 1，无解，结果为空数组
  passed = runTest("用例3【边界】无解", {2}, 1, {}) && passed;
  return passed ? 0 : 1;
}
