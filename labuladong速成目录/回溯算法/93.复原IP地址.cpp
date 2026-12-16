/*
 * @lc app=leetcode.cn id=93 lang=cpp
 * @lcpr version=30404
 *
 * [93] 复原 IP 地址
 * https://leetcode.cn/problems/restore-ip-addresses/description/
 */

#include <algorithm> // sort：runTest 中归一化 IP 地址的输出顺序
#include <iostream>  // cout：runTest、printValue 中打印测试结果
#include <string>    // string、stoi：restoreIpAddresses、backtrack、isValid、join 中处理 IP 段
#include <vector>    // vector：restoreIpAddresses、backtrack、join 中保存 IP 段与结果
using namespace std;

// @lc code=start
class Solution {
public:
  vector<string> res;
  vector<string> track;

  vector<string> restoreIpAddresses(string s) {
    backtrack(s, 0);
    return res;
  }

  // 回溯算法框架
  void backtrack(string &s, int start) {
    if (start == s.length() && track.size() == 4) {
      // base case，走到叶子节点
      // 即整个 s 被成功分割为合法的四部分，记下答案
      res.push_back(join(track, "."));
      return;
    }
    for (int i = start; i < s.length(); i++) {
      if (!isValid(s, start, i)) {
        // s[start..i] 不是合法的 ip 数字，不能分割
        continue;
      }
      if (track.size() >= 4) {
        // 已经分解成 4 部分了，不能再分解了
        break;
      }
      // s[start..i] 是一个合法的 ip 数字，可以进行分割
      // 做选择，把 s[start..i] 放入路径列表中
      track.push_back(s.substr(start, i - start + 1));
      // 进入回溯树的下一层，继续切分 s[i+1..]
      backtrack(s, i + 1);
      // 撤销选择
      track.pop_back();
    }
  }

  // 判断 s[start..end] 是否是一个合法的 ip 段
  bool isValid(string &s, int start, int end) {
    int length = end - start + 1;

    if (length == 0 || length > 3) {
      return false;
    }

    if (length == 1) {
      // 如果只有一位数字，肯定是合法的
      return true;
    }

    if (s[start] == '0') {
      // 多于一位数字，但开头是 0，肯定不合法
      return false;
    }

    if (length <= 2) {
      // 排除了开头是 0 的情况，那么如果是两位数，怎么着都是合法的
      return true;
    }

    // 现在输入的一定是三位数
    if (stoi(s.substr(start, length)) > 255) {
      // 不可能大于 255
      return false;
    } else {
      return true;
    }
  }

  string join(vector<string> &vec, const string &delim) {
    string result;
    for (size_t i = 0; i < vec.size(); ++i) {
      result += vec[i];
      if (i < vec.size() - 1) {
        result += delim;
      }
    }
    return result;
  }
};
// @lc code=end

/*
// @lcpr case=start
// "25525511135"\n
// @lcpr case=end

// @lcpr case=start
// "0000"\n
// @lcpr case=end

// @lcpr case=start
// "101023"\n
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

bool runTest(const string &desc, string text, vector<string> expected) {
  cout << desc << "\n  输入: s = \"" << text << "\"" << endl;
  Solution solution{};
  auto result = solution.restoreIpAddresses(text);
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
  // 用例1（正常情况）：各段不超过 255，合法结果只有 255.255.11.135 和 255.255.111.35
  passed = runTest("用例1【正常】两种合法 IP 地址", "25525511135",
                   {"255.255.11.135", "255.255.111.35"}) && passed;

  // 用例2（边界）：四个 0 必须分别成段，禁止多位前导 0，唯一结果为 0.0.0.0
  passed = runTest("用例2【边界】全零字符串", "0000", {"0.0.0.0"}) && passed;

  // 用例3（正常情况）：排除带前导 0 的多位段后，101023 可复原出五个合法地址
  passed = runTest("用例3【正常】含零的多种分割", "101023",
                   {"1.0.10.23", "1.0.102.3", "10.1.0.23",
                    "10.10.2.3", "101.0.2.3"}) && passed;
  return passed ? 0 : 1;
}
