/*
 * @lc app=leetcode.cn id=1514 lang=cpp
 * @lcpr version=30404
 *
 * [1514] 概率最大的路径
 * https://leetcode.cn/problems/path-with-maximum-probability/description/
 */

#include <cmath>    // fabs：main 中比较浮点结果
#include <iomanip>  // setprecision、fixed：main 中格式化输出概率
#include <iostream> // cout：main 中打印测试结果
#include <queue>    // priority_queue：dijkstar 中按概率取最大值
#include <string>   // string：main 中 runTest 的用例描述
#include <utility>  // pair：buildGraph、dijkstar 中邻接表 {to, prob}
#include <vector>   // vector：maxProbability 参数、buildGraph、dijkstar 中 probTo
using namespace std;

// @lc code=start
class Solution {
public:
  double maxProbability(int n, vector<vector<int>> &edges,
                        vector<double> &succProb, int start_node,
                        int end_node) {
    vector<vector<pair<int, double>>> graph = buildGraph(n, edges, succProb);
    double res = dijkstar(graph, start_node, end_node);
    return res == -1 ? 0 : res;
  }

private:
  struct State {
    int node;
    double probFromStart;
    State(int node, double probFromStart)
        : node(node), probFromStart(probFromStart) {}
    // 需要返回概率最大的优先
    bool operator<(const State &state) const {
      return probFromStart < state.probFromStart;
    }
  };
  vector<vector<pair<int, double>>>
  buildGraph(int n, vector<vector<int>> &edges, vector<double> &succProb) {
    // build graph，无向边等价于双向边，并且需要附带权重值
    vector<vector<pair<int, double>>> graph(n);
    for (int i = 0; i < edges.size(); i++) {
      int from = edges[i][0];
      int to = edges[i][1];
      double weight = succProb[i];
      graph[from].push_back({to, weight});
      graph[to].push_back({from, weight});
    }
    return graph;
  }
  double dijkstar(vector<vector<pair<int, double>>> &graph, int start,
                  int end) {
    priority_queue<State> pq; //默认less，队头是最大值
    int n = graph.size();
    vector<double> probTo(n, 0.0);
    pq.push(State(start, 1.0)); // 开始概率为1
    probTo[start] = 1.0;
    while (!pq.empty()) {
      State cur = pq.top();
      pq.pop();
      int curNode = cur.node;
      double curProbFromStart = cur.probFromStart;
      if (curNode == end) {
        return curProbFromStart;
      }
      if (probTo[curNode] > curProbFromStart)
        continue;
      for (pair<int, double> &edge : graph[curNode]) {
        int nextNode = edge.first;
        double nextProbFromStart = edge.second * curProbFromStart;
        if (probTo[nextNode] >= nextProbFromStart)
          continue;
        pq.push(State(nextNode, nextProbFromStart));
        probTo[nextNode] = nextProbFromStart;
      }
    }
    return -1;
  }
};
// @lc code=end

/*
// @lcpr case=start
// 3\n[[0,1],[1,2],[0,2]]\n[0.5,0.5,0.2]\n0\n2\n
// @lcpr case=end

// @lcpr case=start
// 3\n[[0,1],[1,2],[0,2]]\n[0.5,0.5,0.3]\n0\n2\n
// @lcpr case=end

// @lcpr case=start
// 3\n[[0,1]]\n[0.5]\n0\n2\n
// @lcpr case=end

 */

void runTest(const string &desc, int n, vector<vector<int>> edges,
             vector<double> succProb, int start, int end, double expected) {
  cout << desc << endl;
  cout << "  输入: n = " << n << ", edges = [";
  for (size_t i = 0; i < edges.size(); i++) {
    cout << "[" << edges[i][0] << "," << edges[i][1] << "]"
         << (i + 1 < edges.size() ? "," : "");
  }
  cout << "], succProb = [";
  for (size_t i = 0; i < succProb.size(); i++) {
    cout << succProb[i] << (i + 1 < succProb.size() ? "," : "");
  }
  cout << "], start = " << start << ", end = " << end << endl;
  Solution s;
  double res = s.maxProbability(n, edges, succProb, start, end);
  cout << fixed << setprecision(5) << "  期望: " << expected
       << "，实际: " << res << " -> "
       << (fabs(res - expected) < 1e-5 ? "PASS" : "FAIL") << endl
       << endl;
  cout.unsetf(ios::fixed);
}

int main() {
  // 用例1（正常情况）：0->1->2 概率 0.5*0.5=0.25 大于直连 0.2
  runTest("用例1【正常】经过中间节点概率更大", 3, {{0, 1}, {1, 2}, {0, 2}},
          {0.5, 0.5, 0.2}, 0, 2, 0.25);

  // 用例2（正常情况）：直连 0->2 概率 0.3 大于绕行 0.25
  runTest("用例2【正常】直连概率更大", 3, {{0, 1}, {1, 2}, {0, 2}},
          {0.5, 0.5, 0.3}, 0, 2, 0.3);

  // 用例3（边界）：节点 2 不可达，返回 0
  runTest("用例3【边界】终点不可达", 3, {{0, 1}}, {0.5}, 0, 2, 0.0);
  return 0;
}
