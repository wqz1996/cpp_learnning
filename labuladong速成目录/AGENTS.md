# labuladong速成目录 测试用例编写规则

本目录下每个 `.cpp` 文件是一道 LeetCode 题的 `Solution` 类实现。补充头文件和测试时遵循以下规则，保证每个文件可以单独编译运行。

## 1. 不改动原有代码

- 不修改 `class Solution` 内的代码和注释。
- 不删除文件头部的 `@lc` 注释和末尾的 `@lcpr case` 注释块。

## 2. 头文件

- 放在文件头部注释之后、`// @lc code=start` 之前，按字母序排列，最后加 `using namespace std;`。
- 每个头文件后用行尾注释说明：用到的符号 + 使用它的函数。
- 只在 main/runTest 中使用的也要写明（如 `string`、`iomanip`），不要依赖 `<iostream>` 的传递包含。

```cpp
#include <iostream> // cout：main 中打印测试结果
#include <queue>    // queue：openLock 中 BFS 队列
#include <string>   // string：main 中 runTest 的用例描述
#include <vector>   // vector：openLock 参数 deadends、getNeibors 返回值
using namespace std;

// @lc code=start
```

## 3. 测试代码结构

追加在文件末尾 `@lcpr case` 注释块之后：

- `runTest(desc, 输入参数..., expected)`：
  1. 打印用例描述 `desc`；
  2. 打印输入（数组按 LeetCode 格式 `[[1,2],[3,4]]` 输出）；
  3. 每个用例新建一个 `Solution` 对象（避免成员变量残留状态）；
  4. 打印 `期望: X，实际: Y -> PASS/FAIL`，后跟一个空行。
- 需要时可加打印辅助函数（如 `printGrid`、`printVec`）。
- 可变参数按值传入 `runTest`，再以左值传给 `Solution` 的非 const 引用参数。
- 浮点结果用 `fabs(res - expected) < 1e-5` 比较，并用 `fixed << setprecision(5)` 输出。
- 结果顺序不限的题（返回集合），比较前对期望值和实际值都排序。
- bool 结果用 `boolalpha` 输出 true/false。

## 4. 测试用例来源（必须遵守）

- 测试用例 **只使用** 文件中 `Solution` 类后紧跟的 `@lcpr case` 注释块里的用例，即 `// @lc code=end` 之后的这一段：

```cpp
// @lc code=end

/*
// @lcpr case=start
// [[1,2,2],[3,8,2],[5,3,5]]\n
// @lcpr case=end

// @lcpr case=start
// [[1,2,3],[3,8,4],[5,3,5]]\n
// @lcpr case=end
 ...
 */
```

- main 中的用例与 `@lcpr case` 块 **一一对应、顺序一致、数量相同**，不自行增删用例。
- 每个 case 中用 `\n` 分隔的各项按顺序对应方法的各个参数。
- 若需要新增用例，先在 `@lcpr case` 块中按相同格式添加，再同步到 main。
- 期望值必须先手动推导确认，不能照抄程序输出。
- 根据用例性质标注为【正常】或【边界】（边界如：起点被阻塞、目标不可达、无解、k=0 等参数极值、循环边界等）。
- 发现原实现在某些输入下有问题时，在总结中说明，不改类代码。

## 5. main 函数格式

每个用例上方写注释，说明用例类型（正常 / 边界）、测的是什么、为什么期望这个值；`desc` 字符串以 `用例N【正常】` 或 `用例N【边界】` 开头。

```cpp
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
```

对应终端输出：

```
用例1【正常】绕开死亡密码
  输入: deadends = ["0201","0101","0102","1212","2002"], target = "0202"
  期望: 6，实际: 6 -> PASS

```

## 6. 编译与运行

- 编译产物统一输出到 `labuladong速成目录/bin/`（已在根目录 `.gitignore` 中忽略），不要放在源文件旁边。
- VS Code 的 Run Code 已在根目录 `.vscode/settings.json` 的 `code-runner.executorMap.cpp` 中配置为自动输出到该 bin 目录。
- 命令行（在 `labuladong速成目录` 下）：

```bash
g++ -std=c++17 -g -Wall 最短路径/743.网络延迟时间.cpp -o bin/743.网络延迟时间 && ./bin/743.网络延迟时间
```

- 完成后编译运行，确认无编译错误且所有用例 PASS。
