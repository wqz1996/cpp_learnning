/*
 * @lc app=leetcode.cn id=310 lang=cpp
 * @lcpr version=30404
 *
 * [310] 最小高度树
 * https://leetcode.cn/problems/minimum-height-trees/description/
 */

#include <algorithm> // find：findMinHeightTrees 中查找并删除邻居节点；sort：main 中结果排序
#include <iostream>  // cout：main 中打印测试结果
#include <queue>     // queue：findMinHeightTrees 中存放叶子节点
#include <string>    // string：main 中 runTest 的用例描述
#include <vector>    // vector：findMinHeightTrees 的参数、邻接表 graph、返回值
using namespace std;

// @lc code=start
class Solution {
public:
  vector<int> findMinHeightTrees(int n, vector<vector<int>> &edges) {
    if (n <= 1)
      return vector<int>{0};
    vector<vector<int>> graph(n);
    // 无向图等价于双向图
    for (const vector<int> edge : edges) {
      graph[edge[0]].push_back(edge[1]);
      graph[edge[1]].push_back(edge[0]);
    }
    queue<int> q; // 存叶子节点
    for (int i = 0; i < n; i++) {
      if (graph[i].size() == 1) {
        q.push(i);
      }
    }
    int nodeCount = n;
    while (nodeCount > 2) {
      int sz = q.size();
      nodeCount -= sz;
      for (int i = 0; i < sz; i++) {
        int cur = q.front();
        q.pop();
        // 将所有包含cur的节点移除cur
        for (int neibor : graph[cur]) {
          auto it = find(graph[neibor].begin(), graph[neibor].end(), cur);
          if (it != graph[neibor].end()) {
            graph[neibor].erase(it);
          }
          // 移除cur以后如果只剩1个节点，则说明到了新的叶子节点，放到队列中进行下一轮移除
          if (graph[neibor].size() == 1) {
            q.push(neibor);
          }
        }
      }
    }
    vector<int> res;
    while (!q.empty()) {
      res.push_back(q.front());
      q.pop();
    }
    return res;
  }
};
// @lc code=end

/*
// @lcpr case=start
// 4\n[[1,0],[1,2],[1,3]]\n
// @lcpr case=end

// @lcpr case=start
// 6\n[[3,0],[3,1],[3,2],[3,4],[5,4]]\n
// @lcpr case=end

 */

void printVec(const vector<int> &v) {
  cout << "[";
  for (size_t i = 0; i < v.size(); i++) {
    cout << v[i] << (i + 1 < v.size() ? "," : "");
  }
  cout << "]";
}

void runTest(const string &desc, int n, vector<vector<int>> edges,
             vector<int> expected) {
  cout << desc << endl;
  cout << "  输入: n = " << n << ", edges = [";
  for (size_t i = 0; i < edges.size(); i++) {
    cout << "[" << edges[i][0] << "," << edges[i][1] << "]"
         << (i + 1 < edges.size() ? "," : "");
  }
  cout << "]" << endl;
  Solution s;
  vector<int> res = s.findMinHeightTrees(n, edges);
  // 结果顺序不限，排序后再比较
  sort(res.begin(), res.end());
  sort(expected.begin(), expected.end());
  cout << "  期望: ";
  printVec(expected);
  cout << "，实际: ";
  printVec(res);
  cout << " -> " << (res == expected ? "PASS" : "FAIL") << endl << endl;
}

int main() {
  // 用例1（正常情况）：星形树，中心节点 1 为唯一的最小高度树根
  runTest("用例1【正常】单个根节点", 4, {{1, 0}, {1, 2}, {1, 3}}, {1});

  // 用例2（正常情况）：剥离叶子后剩下 2 个节点 3、4，均为最小高度树根
  runTest("用例2【正常】两个根节点", 6,
          {{3, 0}, {3, 1}, {3, 2}, {3, 4}, {5, 4}}, {3, 4});

  // 用例3（边界）：只有 1 个节点且没有边，结果为 [0]
  runTest("用例3【边界】只有一个节点", 1, {}, {0});
  return 0;
}
