/*
 * @lc app=leetcode.cn id=22 lang=cpp
 * @lcpr version=30404
 *
 * [22] 括号生成
 * https://leetcode.cn/problems/generate-parentheses/description/
 */

#include <algorithm> // sort：runTest 中归一化括号组合的输出顺序
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string：backtrack 中构造括号字符串，runTest 中描述用例
#include <vector>    // vector：generateParenthesis、backtrack 中保存括号组合
using namespace std;

// @lc code=start
class Solution {
public:
  vector<string> generateParenthesis(int n) {
    backtrack(n, n);
    return res;
  }

private:
  string track = "";
  vector<string> res;
  void backtrack(int left, int right) {
    if (right < left)
      return;
    if (left < 0 || right < 0)
      return;
    if (left == 0 && right == 0) {
      res.push_back(track);
      return;
    }
    track.push_back('(');
    backtrack(left - 1, right);
    track.pop_back();

    track.push_back(')');
    backtrack(left, right - 1);
    track.pop_back();
  }
};
// @lc code=end

/*
// @lcpr case=start
// 3\n
// @lcpr case=end

// @lcpr case=start
// 1\n
// @lcpr case=end

 */

void printValue(const vector<string> &values) {
  cout << "[";
  bool first = true;
  for (const auto &value : values) {
    if (!first)
      cout << ",";
    first = false;
    cout << '"' << value << '"';
  }
  cout << "]";
}

bool runTest(const string &desc, int count, vector<string> expected) {
  cout << desc << "\n  输入: n = " << count << endl;
  Solution solution{};
  auto result = solution.generateParenthesis(count);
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
  // 用例1（正常情况）：三对括号共有五种合法排列，任意前缀的右括号不多于左括号
  passed = runTest("用例1【正常】三对括号", 3,
                   {"((()))", "(()())", "(())()", "()(())", "()()()"}) && passed;

  // 用例2（边界）：一对括号只有 () 一种合法排列
  passed = runTest("用例2【边界】一对括号", 1, {"()"}) && passed;
  return passed ? 0 : 1;
}
