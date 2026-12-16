/*
 * @lc app=leetcode.cn id=17 lang=cpp
 * @lcpr version=30404
 *
 * [17] 电话号码的字母组合
 * https://leetcode.cn/problems/letter-combinations-of-a-phone-number/description/
 */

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
