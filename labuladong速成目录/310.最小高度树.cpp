/*
 * @lc app=leetcode.cn id=310 lang=cpp
 * @lcpr version=30404
 *
 * [310] 最小高度树
 * https://leetcode.cn/problems/minimum-height-trees/description/
 */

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
