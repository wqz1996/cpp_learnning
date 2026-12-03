/*
 * @lc app=leetcode.cn id=743 lang=cpp
 * @lcpr version=30404
 *
 * [743] 网络延迟时间
 * https://leetcode.cn/problems/network-delay-time/description/
 */

// @lc code=start
class Solution {
  struct State {
    int node;
    int distFromStart;
    State(int node, int distFromStart)
        : node(node), distFromStart(distFromStart) {}
    // 重载比较器，最小的优先出来
    bool operator>(const State &state) const {
      return distFromStart > state.distFromStart;
    }
  };

public:
  // graph 第一维是from 第二维记录 {to, weight}
  vector<int> dijkstra(vector<vector<pair<int, int>>> &graph, int src) {
    int n = graph.size();
    vector<int> distTo(n, INT_MAX);
    priority_queue<State, vector<State>, greater<State>> pq;
    pq.push(State(src, 0));
    distTo[src] = 0;
    while (!pq.empty()) {
      State cur = pq.top();
      pq.pop();
      int curNode = cur.node;
      int curDistFromStart = cur.distFromStart;
      // 出队时剪枝：
      // pq中可能存在重复节点，如果cur已经找到更低的代价，就没必要再继续从cur找了
      // 注意这里判断没有 =，因为 ==
      // 的时候没找到更短的，所以需要以cur继续探索，可能存在更短的
      if (distTo[curNode] < curDistFromStart)
        continue;
      for (pair<int, int> &neighbor : graph[curNode]) {
        int nextNode = neighbor.first;
        int nextDistFromStart = neighbor.second + curDistFromStart;
        // 入队时剪枝：
        /**
         * 入队时 distTo[nextNode] ==
         * nextDistFromStart，意味着「队列中已经有重复的 State
         * 了」，应该跳过。因为入队时会同步执行 distTo[nextNode] =
         * nextDistFromStart，所以 distTo[nextNode]
         * 等于某个值，就说明之前已经有一个携带同样距离的 state 入过队了，那个
         * state 还在队列里等着扩散（或者已经扩散过了），再入队一个一模一样的
         * state 纯属多余，应该跳过
         *
         */
        if (distTo[nextNode] <= nextDistFromStart)
          continue;
        pq.push(State(nextNode, nextDistFromStart));
        distTo[nextNode] = nextDistFromStart;
      }
    }
    return distTo;
  }
  vector<vector<pair<int, int>>> buildGraph(vector<vector<int>> &times, int n) {
    vector<vector<pair<int, int>>> graph(n + 1);
    for (int i = 1; i <= n; i++) {
      graph[i] = vector<pair<int, int>>();
    }
    for (vector<int> &edge : times) {
      int from = edge[0];
      int to = edge[1];
      int weight = edge[2];
      graph[from].push_back({to, weight});
    }
    return graph;
  }
  int networkDelayTime(vector<vector<int>> &times, int n, int k) {
    vector<vector<pair<int, int>>> graph = buildGraph(times, n);
    vector<int> distTo = dijkstra(graph, k);
    int res = 0;
    for (int i = 1; i <= n; i++) {
      if (distTo[i] == INT_MAX) {
        return -1;
      }
      res = max(distTo[i], res);
    }
    return res;
  }
};
// @lc code=end

/*
// @lcpr case=start
// [[2,1,1],[2,3,1],[3,4,1]]\n4\n2\n
// @lcpr case=end

// @lcpr case=start
// [[1,2,1]]\n2\n1\n
// @lcpr case=end

// @lcpr case=start
// [[1,2,1]]\n2\n2\n
// @lcpr case=end

 */
