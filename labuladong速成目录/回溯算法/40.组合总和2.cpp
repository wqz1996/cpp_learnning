
/*
 * @lc app=leetcode.cn id=40 lang=cpp
 * @lcpr version=30404
 *
 * [40] 组合总和 II
 * https://leetcode.cn/problems/combination-sum-ii/description/
 */

#include <algorithm> // sort：combinationSum2 中排序候选值，runTest 中排序结果
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string：runTest 中的用例描述
#include <vector>    // vector：combinationSum2、backtrack 中保存候选值和组合
using namespace std;

// @lc code=start
class Solution {
private:
  vector<vector<int>> res;
  vector<int> track;
  int tracksum;
  void backtrack(vector<int> &candidates, int target, int idx) {
    if (tracksum == target) {
      res.push_back(track);
      return;
    }
    if (tracksum > target)
      return;
    for (int i = idx; i < candidates.size(); i++) {
      if (i > idx && candidates[i] == candidates[i - 1])
        continue;
      track.push_back(candidates[i]);
      tracksum += candidates[i];
      backtrack(candidates, target, i + 1);
      tracksum -= candidates[i];
      track.pop_back();
    }
  }

public:
  vector<vector<int>> combinationSum2(vector<int> &candidates, int target) {
    sort(candidates.begin(), candidates.end());
    backtrack(candidates, target, 0);
    return res;
  }
};
// @lc code=end

/*
// @lcpr case=start
// [10,1,2,7,6,1,5]\n8\n
// @lcpr case=end

// @lcpr case=start
// [2,5,2,1,2]\n5\n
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
  auto result = solution.combinationSum2(candidates, target);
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
  // 用例1（正常情况）：每个位置只能选一次，去重后和为 8 的组合共有四种
  passed = runTest("用例1【正常】包含重复候选值", {10, 1, 2, 7, 6, 1, 5}, 8,
                   {{1, 1, 6}, {1, 2, 5}, {1, 7}, {2, 6}}) && passed;

  // 用例2（正常情况）：三个 2 不产生重复方案，和为 5 的组合只有 1+2+2 与 5
  passed = runTest("用例2【正常】重复元素去重", {2, 5, 2, 1, 2}, 5,
                   {{1, 2, 2}, {5}}) && passed;
  return passed ? 0 : 1;
}
