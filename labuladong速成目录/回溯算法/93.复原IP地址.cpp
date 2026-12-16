/*
 * @lc app=leetcode.cn id=93 lang=cpp
 * @lcpr version=30404
 *
 * [93] 复原 IP 地址
 * https://leetcode.cn/problems/restore-ip-addresses/description/
 */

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
