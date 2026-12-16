/*
 * @lc app=leetcode.cn id=77 lang=cpp
 * @lcpr version=30404
 *
 * [77] 组合
 * https://leetcode.cn/problems/combinations/description/
 */

#include <algorithm> // sort：runTest 中归一化组合的输出顺序
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string：runTest 中的用例描述
#include <vector>    // vector：combine、backtrack 中保存组合和路径
using namespace std;

// @lc code=start
class Solution {
  vector<vector<int>> res;
  vector<int> track;
  void backtrack(int n, int idx, int k) {
    if (k == track.size()) {
      res.push_back(track);
      return;
    }

    for (int i = idx; i <= n; i++) {
      track.push_back(i);
      backtrack(n, i + 1, k);
      track.pop_back();
    }
  }

public:
  vector<vector<int>> combine(int n, int k) {
    // 要求是给定n，数组为[1...n],因此这里开始为1，
    // 在backtrack里面遍历结束条件是i<=n
    backtrack(n, 1, k);
    return res;
  }
};
// @lc code=end

/*
// @lcpr case=start
// 4\n2\n
// @lcpr case=end

// @lcpr case=start
// 1\n1\n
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

bool runTest(const string &desc, int count, int choose,
             vector<vector<int>> expected) {
  cout << desc << "\n  输入: n = " << count << ", k = " << choose << endl;
  Solution solution{};
  auto result = solution.combine(count, choose);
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
  // 用例1（正常情况）：从 1 到 4 中选两个不同数字，共 C(4,2)=6 种组合
  passed = runTest("用例1【正常】四选二", 4, 2,
                   {{1, 2}, {1, 3}, {1, 4}, {2, 3}, {2, 4}, {3, 4}}) && passed;

  // 用例2（边界）：n=k=1，只能选出唯一元素 1
  passed = runTest("用例2【边界】唯一元素全部选取", 1, 1, {{1}}) && passed;
  return passed ? 0 : 1;
}
