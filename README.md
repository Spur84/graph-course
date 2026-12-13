# C++17 图算法库

项目包含图算法静态库、命令行程序、构建脚本和回归测试。C++ 程序通过 `graph/graph.hpp` 使用公共接口，命令行程序从标准输入读取图并输出计算结果。

## 算法清单

| 类别 | 算法与功能 |
|---|---|
| 简单图运算 | 翻转指定边、取补图、统计两张图各自的边数以及交集和并集的边数。 |
| 连通性 | 基于 DFS 和 low-link 值求无向图割点、分解点双连通分量；用 Tarjan 算法求有向图强连通分量。 |
| 二分图与欧拉迹 | 通过二染色判定二分图；用 Hierholzer 算法构造无向图欧拉迹。 |
| 最短路与保距子图 | 堆优化 Dijkstra 单源最短路；单边改权引起的距离变化计数；Johnson 全源最短路（Bellman–Ford 势函数与 Dijkstra）；逐点 BFS 求无权距离，查询保持三个指定顶点两两距离的最小边数。 |
| 生成树 | Kruskal 与并查集求最小生成森林，返回选边、总权和分量数；Prim 在由异或值定义边权的完全图上求最大生成树总权。 |
| 匹配与边覆盖 | Hopcroft–Karp 求二分图最大匹配；Edmonds 带花树求一般图最大匹配，并据此构造最小边覆盖。 |
| 网络流 | Edmonds–Karp 在残量网络中用 BFS 寻找增广路，计算指定源点到汇点的最大流。 |
| 独立集 | 按顶点编号贪心构造极大独立集，所得点集也构成支配集。 |
| 染色 | 顺序贪心顶点染色；二分图边染色使用最大度 Δ 种颜色，一般简单图边染色使用至多 Δ+1 种颜色。 |
| 平面性 | 先分解点双连通分量，再用 DMP 算法逐块判定可平面性。 |

## 编译和运行

需要支持 C++17 的编译器，以及 PATH 中的 CMake 3.20 或更新版本。Windows 可使用 Visual Studio 的“使用 C++ 的桌面开发”组件，在 Developer PowerShell 里运行。Linux 可使用 GCC。项目只依赖 C++ 标准库。

```powershell
.\run.ps1
```

```sh
sh run.sh
```

脚本会配置并编译静态库、运行 CTest、启动演示。预期最后一行为 `Forest weight = 5, components = 2`。第一次编译完成后，可直接运行程序并传入题号。下面的流网络有一条容量为 1 的直达弧，另一路径受容量 2 限制，总流量为 3。

```powershell
@'
3 3 1 3
1 2 2
2 3 4
1 3 1
'@ | .\build\Release\graph_demo.exe 11
```

Linux 使用 `printf '3 3 1 3\n1 2 2\n2 3 4\n1 3 1\n' | ./build/graph_demo 11`。Windows 单配置生成器的可执行文件位于 `build/graph_demo.exe`。简单图运算、割点、二分图判定和欧拉迹通过下节的类接口调用。

## 在其他 C++ 项目中使用

在调用方的 CMakeLists.txt 中添加以下两行。其中 `graph-course` 是本项目相对于调用方的目录，`my_app` 是调用方已创建的目标。

```cmake
add_subdirectory(graph-course)
target_link_libraries(my_app PRIVATE course_graph)
```

```cpp
#include "graph/graph.hpp"
#include <iostream>

int main() {
    course::GraphPair pair(3);
    pair.toggle_edges(1, {{1,2}, {2,3}});
    pair.toggle_edges(2, {{2,1}});
    auto [intersection, total] = pair.intersection_union_edge_counts();
    std::cout << intersection << ' ' << total << '\n'; // 1 2

    course::GraphAlgorithms path(3, {{1,2}, {2,3}});
    std::cout << path.articulation_points().at(0) << '\n'; // 2

    course::FlowNetwork network(3);
    network.add_arc(1, 2, 5);
    network.add_arc(2, 3, 2);
    std::cout << network.maximum_flow(1, 3) << '\n'; // 2
}
```

| 公共类 | 输入、返回值和用途 |
|---|---|
| GraphPair | 两张共享顶点集的无向简单图。编号 1、2 选择底图，toggle_edges 翻转给定边，complement 取补，edge_counts 返回两图边数，intersection_union_edge_counts 返回交、并边数。四类存在状态配合补图标志，使取补和查询均为 O(1)。 |
| GraphAlgorithms | 用顶点数和无向边列表构造。articulation_points 返回割点编号，is_bipartite 判断所有分量，euler_trail 返回欧拉迹顶点序列，无解时为空。三种查询均为 O(V+E)。 |
| WeightedGraph | add_edge 添加带整数权的无向边，可有重边。minimum_spanning_forest 返回总权、选中边的端点和分量数。greedy_coloring 返回按顶点编号索引的颜色数组，下标 0 留空。maximal_independent_set 返回极大独立集顶点。 |
| FlowNetwork | add_arc 添加非负容量弧，支持反向弧和平行弧。maximum_flow(s,t) 返回 64 位流量，每次查询使用独立残量网络。同源汇返回 0。Edmonds–Karp 时间 O(VE²)，空间 O(V+E)。 |
| CourseProblems | run(id, input, output) 接受标准流或字符串流，将整道题的答案写入输出流。每次调用独立创建求解器，适用于批处理和测试。用法示例见 tests/course.cpp。 |

## 命令行输入与输出

运行 `graph_demo <编号>` 选择计算功能。默认顶点从 1 开始，编号 10 从 0 开始。表中 T 表示先输入测试组数，后续描述对每组重复。权重、容量和顶点编号按整数读入。

| 编号 | 功能 | 输入 → 输出 |
|---|---|---|
| 1 | 单边改权后的距离变化计数 | n m s M，随后 m 条 u v w，可在末尾加终点 t。统计把一条边改为 [1,M] 中另一整数后，源点距离数组或指定 s–t 距离改变的方案数。无 t 时用文件结束标记输入结束。 |
| 4 | 保距子图，多源点逐次 BFS 和候选点组合 | n m q，无向边，随后 q 个查询。1 u v 输出距离；2 a b c 输出同时保持三对距离所需的最少边数。三点查询使用同一连通分量中的顶点。 |
| 5 | 点双连通分量，Tarjan | n m 和无向边，输出分量数，再逐行输出大小及成员。孤立点单列，割点可出现多次。 |
| 6 | 二分图最大匹配，Hopcroft–Karp | T；左部点数、右部点数、边数及左右端点对。输出匹配大小，两部各自从 1 编号。 |
| 7 | 单源最短路变化计数 | 格式同 1 的无终点模式。输出计数，所用基础算法为堆优化 Dijkstra。 |
| 8 | 全源最短路，Johnson | n m 和有向边 u v w。每个源点输出距离校验值，即对所有 j 的 j+abs(distance) 逐项异或；不可达距离按 0 参与校验。支持负边，发现负环抛出异常。 |
| 9 | 隐式完全图最大生成树，Prim | n 和 n 对非负属性 t,b；边权为 min(tᵤ XOR bᵥ, bᵤ XOR tᵥ)。输出最大总权。 |
| 10 | 强连通分量，Tarjan | T；n m 和有向边。顶点范围 [0,n)，输出大小超过 1 的强连通分量数。 |
| 11 | 最大流，Edmonds–Karp | n m s t 及有向弧 u v capacity，输出最大流量。与公共 FlowNetwork 共用实现。 |
| 12 | 一般图最小边覆盖，Edmonds 带花树 | T；n m 和无向边。先求最大匹配，再给每个失配点补边。输出边数和端点；有孤立点时输出 -1。 |
| 13 | 边染色 | T；n m 和简单无向边。按输入边序输出颜色。二分图用最大度 Δ 种颜色，一般简单图用至多 Δ+1 种。可行方案可能有多个。 |
| 14 | 平面图判定 | T；n m 和简单无向边。先拆点双连通分量，再逐块进行 DMP 嵌入判定。每组输出 YES 或 NO。 |

## 输入范围

1、7 使用连通无向图和范围 [1,M] 的正权；8 要求距离与重赋权运算可用 64 位整数表示。部分求解器使用固定大小的数组，建议上限为 4 号 5000 点、5 号 500000 点、6 号每侧 100000 点且最多 1000000 条边、10 号 30000 点、12 号 400 点、14 号 2500 点。4 号的距离矩阵单独约占 50 MB；递归 DFS 在很长的链图上还受运行环境栈大小约束。GraphPair 以及编号 12、13、14 的求解器使用无自环的简单图。

## 文件与验证

- `templates/` 保存独立的算法源码。
- `include/graph/graph.hpp` 是公共入口，`include/graph/` 下按算法拆分实现。
- `src/problems.cpp` 按命令行编号选择求解器，`src/main.cpp` 提供命令行程序。
- `tests/course.cpp` 检验求解器输出和图论性质，包括反向端点、孤立点、负权、三角形染色和非平面图。测试失败会以非零状态退出。

构建后可单独执行 `ctest --test-dir build -C Release --output-on-failure`。


## 从干净环境运行测试

在已安装 Git、CMake 和 C++17 编译器的 Linux 环境中运行以下命令。`run.sh` 自动创建 `build/`、编译并运行 CTest。构建或测试失败时，脚本以非零状态退出。

```sh
git clone https://github.com/Spur84/graph-course.git
cd graph-course
sh run.sh
```

自定义用例可直接通过标准输入传给已构建的程序。例如以下网络的两条路径容量分别为 4 和 3，期望输出为 7。命令成功时退出码为 0。

```sh
actual=$(printf '%s\n' '4 4 1 4' '1 2 4' '2 4 4' '1 3 3' '3 4 3' | ./build/graph_demo 11)
test "$actual" = 7
```
