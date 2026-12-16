/*
 * @lc app=leetcode.cn id=131 lang=cpp
 * @lcpr version=30404
 *
 * [131] 分割回文串
 * https://leetcode.cn/problems/palindrome-partitioning/description/
 */

#include <algorithm> // sort：runTest 中归一化分割方案的输出顺序
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string：partition、backtrack、isPalindrome 的字符串参数
#include <vector>    // vector：partition、backtrack 中保存分割方案
using namespace std;

// @lc code=start
class Solution {
  vector<vector<string>> res;
  vector<string> track;

public:
  vector<vector<string>> partition(string s) {
    backtrack(s, 0);
    return res;
  }

  // 回溯算法框架
  void backtrack(string s, int start) {
    if (start == s.length()) {
      // base case，走到叶子节点
      // 即整个 s 被成功分割为若干个回文子串，记下答案
      res.push_back(track);
    }
    for (int i = start; i < s.length(); i++) {
      if (!isPalindrome(s, start, i)) {
        // s[start..i] 不是回文串，不能分割
        continue;
      }
      // s[start..i] 是一个回文串，可以进行分割
      // 做选择，把 s[start..i] 放入路径列表中
      track.push_back(s.substr(start, i - start + 1));
      // 进入回溯树的下一层，继续切分 s[i+1..]
      backtrack(s, i + 1);
      // 撤销选择
      track.pop_back();
    }
  }

  // 用双指针技巧判断 s[lo..hi] 是否是一个回文串
  bool isPalindrome(string s, int lo, int hi) {
    while (lo < hi) {
      if (s[lo] != s[hi]) {
        return false;
      }
      lo++;
      hi--;
    }
    return true;
  }
};
// @lc code=end

/*
// @lcpr case=start
// "aab"\n
// @lcpr case=end

// @lcpr case=start
// "a"\n
// @lcpr case=end
 */

void printValue(const string &value) {
  cout << '"' << value << '"';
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

bool runTest(const string &desc, string text,
             vector<vector<string>> expected) {
  cout << desc << "\n  输入: s = ";
  printValue(text);
  cout << endl;
  Solution solution{};
  auto result = solution.partition(text);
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
  // 用例1（正常情况）：aab 可分为 a|a|b 或 aa|b，共两种回文分割方案
  passed = runTest("用例1【正常】两种回文分割", "aab",
                   {{"a", "a", "b"}, {"aa", "b"}}) && passed;

  // 用例2（边界）：单个字符本身是回文串，只有一种分割方案
  passed = runTest("用例2【边界】单字符", "a", {{"a"}}) && passed;
  return passed ? 0 : 1;
}
