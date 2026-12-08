/*
 * @lc app=leetcode.cn id=787 lang=cpp
 * @lcpr version=30404
 *
 * [787] K 站中转内最便宜的航班
 * https://leetcode.cn/problems/cheapest-flights-within-k-stops/description/
 */

#include <climits>    // INT_MAX：dijkstar 中 priceTo 初始化
#include <functional> // greater：dijkstar 中小顶堆比较器
#include <iostream>   // cout：main 中打印测试结果
#include <queue>      // priority_queue：dijkstar 中按价格取最小值
#include <string>     // string：main 中 runTest 的用例描述
#include <utility>    // pair：buildGraph、dijkstar 中邻接表 {to, price}
#include <vector>     // vector：findCheapestPrice 参数、buildGraph、dijkstar
using namespace std;

// @lc code=start
class Solution {
public:
  int findCheapestPrice(int n, vector<vector<int>> &flights, int src, int dst,
                        int k) {
    if (flights.empty())
      return -1;
    vector<vector<pair<int, int>>> graph = buildGraph(flights, n);
    // 这里k是最多经过的节点个数，所以边数是k+1， 0->1->2
    // 经过一个1节点，经过0-1, 1-2两个边
    return dijkstar(graph, src, dst, k + 1);
  }

private:
  // 标准带权重有向图邻接表建图
  vector<vector<pair<int, int>>> buildGraph(vector<vector<int>> &edges, int n) {
    vector<vector<pair<int, int>>> graph(n);
    for (vector<int> &edge : edges) {
      int from = edge[0];
      int to = edge[1];
      int weight = edge[2];
      graph[from].push_back({to, weight});
    }
    return graph;
  }
  struct State {
    int node;
    int priceFromStart; // src到当前节点的总价格
    int distFromStart;  // src到当前节点经过的边数
    State(int node, int distFromStart, int priceFromStart)
        : node(node), distFromStart(distFromStart),
          priceFromStart(priceFromStart) {}
    // 返回最小值
    bool operator>(const State state) const {
      return priceFromStart > state.priceFromStart;
    }
  };

  int dijkstar(vector<vector<pair<int, int>>> &graph, int src, int dst, int k) {
    // 队头是最小值
    priority_queue<State, vector<State>, greater<State>> pq;
    int n = graph.size();
    // priceTo[i][j] 表示src到i经过j条边的最低价格,
    // 也就是第一维记录节点，第二维记录src到i经过的边数
    /**
     * 比如题目允许 K = 1 次中转，外面传入 K + 1 = 2，表示最多走 2 条边；里面开
     * 2 + 1 = 3 列，分别记录走了 0、1、2 条边的状态。两次 +1 的用途不一样。
     */
    vector<vector<int>> priceTo(
        n,
        vector<int>(k + 1,
                    INT_MAX)); // 这里初始化为最大值用于判断是否存在更便宜的路径
    pq.push(State(src, 0, 0));
    priceTo[src][0] = 0; // 这里可以初始化，也可以去掉，下面条件天然会跳过这个值
    while (!pq.empty()) {
      State cur = pq.top();
      pq.pop();
      int curNode = cur.node;
      int curDistFromStart = cur.distFromStart;
      int curPriceFromStart = cur.priceFromStart;
      if (priceTo[curNode][curDistFromStart] < curPriceFromStart)
        continue;
      if (curNode == dst)
        return curPriceFromStart;
      for (pair<int, int> &edge : graph[curNode]) {
        int nextNode = edge.first;
        int nextDistFromStart = curDistFromStart + 1;
        int nextPriceFromStart = curPriceFromStart + edge.second;
        if (nextDistFromStart > k ||
            priceTo[nextNode][nextDistFromStart] <= nextPriceFromStart)
          continue;
        priceTo[nextNode][nextDistFromStart] = nextPriceFromStart;
        pq.push(State(nextNode, nextDistFromStart, nextPriceFromStart));
      }
    }
    return -1;
  }
};
// @lc code=end

/*
// @lcpr case=start
// 4\n[[0,1,100],[1,2,100],[2,0,100],[1,3,600],[2,3,200]]\n0\n3\n1\n
// @lcpr case=end

// @lcpr case=start
// 3\n[[0,1,100],[1,2,100],[0,2,500]]\n0\n2\n1\n
// @lcpr case=end

// @lcpr case=start
// 3\n[[0,1,100],[1,2,100],[0,2,500]]\n0\n2\n0\n
// @lcpr case=end

 */

void runTest(const string &desc, int n, vector<vector<int>> flights, int src,
             int dst, int k, int expected) {
  cout << desc << endl;
  cout << "  输入: n = " << n << ", flights = [";
  for (size_t i = 0; i < flights.size(); i++) {
    cout << "[" << flights[i][0] << "," << flights[i][1] << ","
         << flights[i][2] << "]" << (i + 1 < flights.size() ? "," : "");
  }
  cout << "], src = " << src << ", dst = " << dst << ", k = " << k << endl;
  Solution s;
  int res = s.findCheapestPrice(n, flights, src, dst, k);
  cout << "  期望: " << expected << "，实际: " << res << " -> "
       << (res == expected ? "PASS" : "FAIL") << endl
       << endl;
}

int main() {
  // 用例1（正常情况）：0->1->2->3 价格 400 但需中转 2 次超过 k=1，
  // 只能选 0->1->3，价格 700
  runTest("用例1【正常】更便宜路线超出中转次数", 4,
          {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}}, 0,
          3, 1, 700);

  // 用例2（正常情况）：k=1 允许中转 1 次，0->1->2 价格 200 低于直飞 500
  runTest("用例2【正常】中转一次更便宜", 3,
          {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}}, 0, 2, 1, 200);

  // 用例3（边界）：k=0 不允许中转，只能直飞 0->2，价格 500
  runTest("用例3【边界】k=0 只能直飞", 3,
          {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}}, 0, 2, 0, 500);
  return 0;
}
