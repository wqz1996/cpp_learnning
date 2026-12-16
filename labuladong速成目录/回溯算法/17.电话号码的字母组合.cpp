/*
 * @lc app=leetcode.cn id=17 lang=cpp
 * @lcpr version=30404
 *
 * [17] 电话号码的字母组合
 * https://leetcode.cn/problems/letter-combinations-of-a-phone-number/description/
 */

#include <algorithm>     // sort：runTest 中归一化字母组合的输出顺序
#include <iostream>      // cout：runTest、printValue 中打印测试结果
#include <string>        // string：letterCombinations、backtrack 中处理数字与字母
#include <unordered_map> // unordered_map：backtrack 使用数字到字母的 mapping
#include <vector>        // vector：letterCombinations、backtrack 中保存字母组合
using namespace std;

// @lc code=start
class Solution {
private:
  // 每个数字到字母的映射
  unordered_map<char, string> mapping = {
      {'2', "abc"}, {'3', "def"},  {'4', "ghi"}, {'5', "jkl"},
      {'6', "mno"}, {'7', "pqrs"}, {'8', "tuv"}, {'9', "wxyz"}};
  vector<string> res;
  string track;

public:
  vector<string> letterCombinations(string digits) {
    backtrack(digits, 0);
    return res;
  }
  void backtrack(string &digits, int start) {
    if (track.size() == digits.size()) {
      res.push_back(track);
      return;
    }
    char digit = digits[start];
    for (char c : mapping[digit]) {
      track += c;
      backtrack(digits, start + 1);
      track.pop_back();
    }
  }
};
// @lc code=end

/*
// @lcpr case=start
// "23"\n
// @lcpr case=end

// @lcpr case=start
// "2"\n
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

bool runTest(const string &desc, string digits, vector<string> expected) {
  cout << desc << "\n  输入: digits = \"" << digits << "\"" << endl;
  Solution solution{};
  auto result = solution.letterCombinations(digits);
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
  // 用例1（正常情况）：2 对应 abc，3 对应 def，笛卡尔积得到 3*3=9 种组合
  passed = runTest("用例1【正常】两个数字的组合", "23",
                   {"ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"}) && passed;

  // 用例2（边界）：只有数字 2，结果就是它对应的三个单字符
  passed = runTest("用例2【边界】单个数字", "2", {"a", "b", "c"}) && passed;
  return passed ? 0 : 1;
}
