/*
 * @lc app=leetcode.cn id=1514 lang=cpp
 * @lcpr version=30404
 *
 * [1514] 概率最大的路径
 * https://leetcode.cn/problems/path-with-maximum-probability/description/
 */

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
