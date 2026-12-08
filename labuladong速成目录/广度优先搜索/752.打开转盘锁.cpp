/*
 * @lc app=leetcode.cn id=752 lang=cpp
 * @lcpr version=30404
 *
 * [752] 打开转盘锁
 * https://leetcode.cn/problems/open-the-lock/description/
 */

#include <iostream>      // cout：main 中打印测试结果
#include <queue>         // queue：openLock 中 BFS 队列
#include <string>        // string：openLock、plusOne、minusOne、getNeibors 中的密码
#include <unordered_set> // unordered_set：成员 visited，openLock 中记录已访问/死亡密码
#include <vector>        // vector：openLock 参数 deadends、getNeibors 返回值
using namespace std;

// @lc code=start
class Solution {
public:
  unordered_set<string> visited;
  int openLock(vector<string> &deadends, string target) {
    int step = 0;
    queue<string> q;
    q.push("0000");
    for (string d : deadends) {
      visited.insert(d);
    }
    // 如果起点已经在死亡密码里，必然无解
    if (visited.count("0000"))
      return -1;
    while (!q.empty()) {
      int sz = q.size();
      for (int i = 0; i < sz; i++) {
        string cur = q.front();
        q.pop();
        if (cur == target) {
          return step;
        }
        for (string neibor : getNeibors(cur)) {
          if (!visited.count(neibor)) {
            visited.insert(neibor);
            q.push(neibor);
          }
        }
      }
      step++;
    }
    return -1;
  }

private:
  // 向上转动第i位数字
  string plusOne(string s, int i) {
    if (s[i] == '9') {
      s[i] = '0';
    } else {
      s[i] += 1;
    }
    return s;
  }
  // 向下转动第i位数字
  string minusOne(string s, int i) {
    if (s[i] == '0') {
      s[i] = '9';
    } else {
      s[i] -= 1;
    }
    return s;
  }
  vector<string> getNeibors(string s) {
    vector<string> neibors;
    for (int i = 0; i < 4; i++) {
      neibors.push_back(plusOne(s, i));
      neibors.push_back(minusOne(s, i));
    }
    return neibors;
  }
};
// @lc code=end

/*
// @lcpr case=start
// ["0201","0101","0102","1212","2002"]\n"0202"\n
// @lcpr case=end

// @lcpr case=start
// ["8888"]\n"0009"\n
// @lcpr case=end

// @lcpr case=start
// ["8887","8889","8878","8898","8788","8988","7888","9888"]\n"8888"\n
// @lcpr case=end

 */

void runTest(const string &desc, vector<string> deadends, string target,
             int expected) {
  cout << desc << endl;
  cout << "  输入: deadends = [";
  for (size_t i = 0; i < deadends.size(); i++) {
    cout << "\"" << deadends[i] << "\"" << (i + 1 < deadends.size() ? "," : "");
  }
  cout << "], target = \"" << target << "\"" << endl;
  // visited 是成员变量，每个用例使用新的 Solution 对象
  Solution s;
  int res = s.openLock(deadends, target);
  cout << "  期望: " << expected << "，实际: " << res << " -> "
       << (res == expected ? "PASS" : "FAIL") << endl
       << endl;
}

int main() {
  // 用例1（正常情况）：绕开死亡密码，最少 6 步到达 0202
  runTest("用例1【正常】绕开死亡密码",
          {"0201", "0101", "0102", "1212", "2002"}, "0202", 6);

  // 用例2（边界）：末位 0 向下转动一次循环到 9，只需 1 步到达 0009
  runTest("用例2【边界】0 向下循环到 9", {"8888"}, "0009", 1);

  // 用例3（边界）：目标 8888 的 8 个邻居全是死亡密码，无法到达，返回 -1
  runTest("用例3【边界】目标被死亡密码包围",
          {"8887", "8889", "8878", "8898", "8788", "8988", "7888", "9888"},
          "8888", -1);
  return 0;
}
