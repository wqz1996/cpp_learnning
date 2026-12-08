/*
 * @lc app=leetcode.cn id=841 lang=cpp
 * @lcpr version=30404
 *
 * [841] 钥匙和房间
 * https://leetcode.cn/problems/keys-and-rooms/description/
 */

#include <iostream> // cout：main 中打印测试结果
#include <queue>    // queue：canVisitAllRooms 中 BFS 队列
#include <string>   // string：main 中 runTest 的用例描述
#include <vector>   // vector：canVisitAllRooms 参数 rooms、visited 数组
using namespace std;

// @lc code=start
class Solution {
public:
  bool canVisitAllRooms(vector<vector<int>> &rooms) {
    int n = rooms.size();
    vector<bool> visited(n, false);
    visited[0] = true;
    queue<int> q;
    q.push(0);

    while (!q.empty()) {
      int sz = q.size();
      for (int i = 0; i < sz; i++) {
        int cur = q.front();
        q.pop();
        for (int room : rooms[cur]) {
          if (!visited[room]) {
            visited[room] = true;
            q.push(room);
          }
        }
      }
    }
    for (bool v : visited) {
      if (!v) {
        return false;
      }
    }
    return true;
  }
};
// @lc code=end

/*
// @lcpr case=start
// [[1],[2],[3],[]]\n
// @lcpr case=end

// @lcpr case=start
// [[1,3],[3,0,1],[2],[0]]\n
// @lcpr case=end

 */

void runTest(const string &desc, vector<vector<int>> rooms, bool expected) {
  cout << desc << endl;
  cout << "  输入: rooms = [";
  for (size_t i = 0; i < rooms.size(); i++) {
    cout << "[";
    for (size_t j = 0; j < rooms[i].size(); j++) {
      cout << rooms[i][j] << (j + 1 < rooms[i].size() ? "," : "");
    }
    cout << "]" << (i + 1 < rooms.size() ? "," : "");
  }
  cout << "]" << endl;
  Solution s;
  bool res = s.canVisitAllRooms(rooms);
  cout << boolalpha << "  期望: " << expected << "，实际: " << res << " -> "
       << (res == expected ? "PASS" : "FAIL") << endl
       << endl;
}

int main() {
  // 用例1（正常情况）：0->1->2->3 链式拿到钥匙，可以访问所有房间
  runTest("用例1【正常】可以访问所有房间", {{1}, {2}, {3}, {}}, true);

  // 用例2（正常情况）：房间 2 的钥匙只在房间 2 里，无法进入，返回 false
  runTest("用例2【正常】存在无法进入的房间", {{1, 3}, {3, 0, 1}, {2}, {0}},
          false);

  // 用例3（边界）：只有一个房间（初始已打开），返回 true
  runTest("用例3【边界】只有一个房间", {{}}, true);
  return 0;
}
