/*
 * @lc app=leetcode.cn id=1631 lang=cpp
 * @lcpr version=30404
 *
 * [1631] 最小体力消耗路径
 * https://leetcode.cn/problems/path-with-minimum-effort/description/
 */

// @lc code=start
class Solution {
private:
  struct State {
    int row, col;
    int effortFromStart;
    State(int row, int col, int effortFromStart)
        : row(row), col(col), effortFromStart(effortFromStart) {}
    bool operator>(const State &state) const {
      return effortFromStart > state.effortFromStart;
    }
  };
  int dijkstar(vector<vector<int>> &graph) {
    int m = graph.size(), n = graph[0].size();
    vector<vector<int>> distTo(m, vector<int>(n, INT_MAX));
    priority_queue<State, vector<State>, greater<State>> pq;
    pq.push(State(0, 0, 0));
    distTo[0][0] = 0;
    while (!pq.empty()) {
      State cur = pq.top();
      pq.pop();
      int curRow = cur.row;
      int curCol = cur.col;
      int curEffortFromStart = cur.effortFromStart;
      if (distTo[curRow][curCol] < curEffortFromStart)
        continue;
      // 判断是是否到底目标点
      if (curRow == m - 1 && curCol == n - 1)
        return distTo[curRow][curCol];
      for (vector<int> &neighbor : getNeighbor(graph, curRow, curCol)) {
        int nextRow = neighbor[0];
        int nextCol = neighbor[1];
        // 这里根据题意，下一个代价计算方式：是当前和下一个位置高度差的绝对值与之前最大代价再取最大
        int nextEffortFromStart =
            max(curEffortFromStart,
                abs(graph[curRow][curCol] - graph[nextRow][nextCol]));
        if (distTo[nextRow][nextCol] <= nextEffortFromStart)
          continue;
        distTo[nextRow][nextCol] = nextEffortFromStart;
        pq.push(State(nextRow, nextCol, nextEffortFromStart));
      }
    }
    return -1;
  }
  vector<vector<int>> getNeighbor(const vector<vector<int>> &graph, int row,
                                  int col) {
    vector<vector<int>> neighbors;
    vector<vector<int>> dir{{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    int m = graph.size(), n = graph[0].size();
    for (int i = 0; i < 4; i++) {
      int nextRow = row + dir[i][0];
      int nextCol = col + dir[i][1];
      if (nextRow >= 0 && nextRow < m && nextCol >= 0 && nextCol < n) {
        neighbors.push_back({nextRow, nextCol});
      }
    }
    return neighbors;
  }

public:
  int minimumEffortPath(vector<vector<int>> &heights) {
    return dijkstar(heights);
  }
};
// @lc code=end

/*
// @lcpr case=start
// [[1,2,2],[3,8,2],[5,3,5]]\n
// @lcpr case=end

// @lcpr case=start
// [[1,2,3],[3,8,4],[5,3,5]]\n
// @lcpr case=end

// @lcpr case=start
// [[1,2,1,1,1],[1,2,1,2,1],[1,2,1,2,1],[1,2,1,2,1],[1,1,1,2,1]]\n
// @lcpr case=end

 */
