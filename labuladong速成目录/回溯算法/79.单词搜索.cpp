#include <iostream> // cout、boolalpha：runTest、printValue 中打印棋盘与布尔结果
#include <string>   // string：exist、dfs 中匹配单词，runTest 中描述用例
#include <vector>   // vector：exist、dfs 中保存字符棋盘
using namespace std;

// @lc code=start
class Solution {
  bool found = false;

public:
  bool exist(vector<vector<char>> &board, string word) {
    int m = board.size(), n = board[0].size();
    for (int i = 0; i < m; i++) {
      for (int j = 0; j < n; j++) {
        dfs(board, i, j, word, 0);
        if (found) {
          return true;
        }
      }
    }
    return false;
  }

  // 从 (i, j) 开始向四周搜索，试图匹配 word[p..]
  void dfs(vector<vector<char>> &board, int i, int j, string &word, int p) {
    if (p == word.length()) {
      // 整个 word 已经被匹配完，找到了一个答案
      found = true;
      return;
    }
    if (found) {
      // 已经找到了一个答案，不用再搜索了
      return;
    }
    int m = board.size(), n = board[0].size();
    if (i < 0 || j < 0 || i >= m || j >= n) {
      return;
    }
    if (board[i][j] != word[p]) {
      return;
    }

    // 已经匹配过的字符，我们给它添一个负号作为标记，避免走回头路
    board[i][j] = -board[i][j];
    // word[p] 被 board[i][j] 匹配，开始向四周搜索 word[p+1..]
    dfs(board, i + 1, j, word, p + 1);
    dfs(board, i, j + 1, word, p + 1);
    dfs(board, i - 1, j, word, p + 1);
    dfs(board, i, j - 1, word, p + 1);
    board[i][j] = -board[i][j];
  }
};
// @lc code=end

/*
// @lcpr case=start
// [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]]\n"ABCCED"\n
// @lcpr case=end

// @lcpr case=start
// [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]]\n"SEE"\n
// @lcpr case=end

// @lcpr case=start
// [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]]\n"ABCB"\n
// @lcpr case=end
 */

void printValue(char value) {
  cout << '"' << value << '"';
}

template <typename Value>
void printValue(const vector<Value> &values) {
  cout << "[";
  bool first = true;
  for (const auto &value : values) {
    if (!first)
      cout << ",";
    first = false;
    printValue(value);
  }
  cout << "]";
}

bool runTest(const string &desc, vector<vector<char>> board, string word,
             bool expected) {
  cout << desc << "\n  输入: board = ";
  printValue(board);
  cout << ", word = \"" << word << "\"" << endl;
  Solution solution{};
  bool result = solution.exist(board, word);
  bool passed = result == expected;
  cout << boolalpha << "  期望: " << expected << "，实际: " << result
       << " -> " << (passed ? "PASS" : "FAIL") << endl << endl;
  return passed;
}

int main() {
  bool passed = true;
  // 用例1（正常情况）：路径 (0,0)->(0,1)->(0,2)->(1,2)->(2,2)->(2,1) 拼成 ABCCED
  passed = runTest("用例1【正常】沿相邻格子匹配单词",
                   {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}},
                   "ABCCED", true) && passed;

  // 用例2（正常情况）：路径 (1,3)->(2,3)->(2,2) 拼成 SEE
  passed = runTest("用例2【正常】从右侧开始匹配",
                   {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}},
                   "SEE", true) && passed;

  // 用例3（边界）：ABCB 需要再次使用唯一的 B 格子，但题目禁止重复使用同一格子
  passed = runTest("用例3【边界】不能重复使用格子",
                   {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}},
                   "ABCB", false) && passed;
  return passed ? 0 : 1;
}
