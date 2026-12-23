# DataStructLab · 数据结构实验平台

一套围绕**数据结构**课程整理的学习仓库：既有可直接交互的**算法动画 / 实验室网页**，也有配套的 **C / Python 实现源码**。页面按严蔚敏《数据结构（C语言版）》的章节框架组织，点击即在右侧打开对应实验，支持关键词搜索、章节筛选和深链分享。

> 🌐 **在线访问（GitHub Pages）**：<https://liutongling.github.io/DataStructLab/>
>
> B+ 树实验室直达：<https://liutongling.github.io/DataStructLab/#bplus>
>
> 源码仓库：<https://github.com/liutongling/DataStructLab>

---

## 这个仓库里有什么

| 部分 | 内容 |
| --- | --- |
| `index.html` | Pages 首页 / 实验平台外壳：章节导航 + 搜索 + iframe 预览 + 复制链接 + 新窗口打开，自动记忆上次实验，适配深浅色与手机端 |
| `DataStructLab/` | 13 个**单文件 HTML** 实验，零依赖、零构建，双击即可运行 |
| `ProjectC/` | C 语言实现：37 个 `.c` + 34 个 `.h`，按章节目录分组，CMake 工程（C11） |
| `PtojectPy/` | Python 实现：树、图、B 树等 10 个脚本（目录名沿用仓库原有拼写 `PtojectPy`） |
| `.nojekyll` | 关闭 GitHub Pages 的 Jekyll 处理，保证 HTML 与中文文件名按原样发布 |

实验平台按 12 章框架组织，当前覆盖 **6 章、13 个实验**（第 3、4、5、6、7、9 章）；未覆盖章节会显示「未覆盖」，方便后续按章补全。

## 实验清单（在线直达）

链接格式为 `https://liutongling.github.io/DataStructLab/#<实验 id>`，`#` 后面就是实验 id，可直接分享给同学定位到具体动画。

| 章节 | 实验 | 知识点 | 直达 |
| --- | --- | --- | --- |
| 第 3 章 栈和队列 | LeetCode 1249 · 移除无效括号 | 栈的应用 · 括号匹配 | [#lc1249](https://liutongling.github.io/DataStructLab/#lc1249) |
| 第 3 章 栈和队列 | LeetCode 1823 · 圆环与队列 | 队列的应用 · 约瑟夫环 | [#lc1823](https://liutongling.github.io/DataStructLab/#lc1823) |
| 第 4 章 串 | BF 蛮力法 · 模式串匹配 | 串的模式匹配 | [#bf](https://liutongling.github.io/DataStructLab/#bf) |
| 第 4 章 串 | KMP · next 数组（暴力求法） | next 数组推导 | [#next-bf](https://liutongling.github.io/DataStructLab/#next-bf) |
| 第 4 章 串 | KMP · next 数组优化版 | `NextFunction_Pro` | [#next-pro](https://liutongling.github.io/DataStructLab/#next-pro) |
| 第 5 章 数组和广义表 | 广义表 · 头尾链表构造 `InitStrToList` | 广义表存储与建表 | [#gl-init](https://liutongling.github.io/DataStructLab/#gl-init) |
| 第 5 章 数组和广义表 | 广义表 · `AppendTable1` 包一层 | 广义表添加元素 | [#gl-append](https://liutongling.github.io/DataStructLab/#gl-append) |
| 第 6 章 树和二叉树 | 先序序列建树 · 共享游标 d | 递归先序建树 | [#tree-build](https://liutongling.github.io/DataStructLab/#tree-build) |
| 第 6 章 树和二叉树 | `PreSequence` · 栈 + rNode | 非递归先序序列 | [#pre-seq](https://liutongling.github.io/DataStructLab/#pre-seq) |
| 第 7 章 图 | 图的遍历 · DFS 栈 / BFS 队列 | 深度优先与广度优先 | [#graph](https://liutongling.github.io/DataStructLab/#graph) |
| 第 9 章 查找 | B-树交互实验室 | 动态查找表 · 多路平衡 | [#btree](https://liutongling.github.io/DataStructLab/#btree) |
| 第 9 章 查找 | B+树交互实验室 · 严蔚敏版 | 动态查找表 · B+树 | [#bplus](https://liutongling.github.io/DataStructLab/#bplus) |
| 第 9 章 查找 | 红黑树交互实验室 | 平衡查找树（教材拓展） | [#redblack](https://liutongling.github.io/DataStructLab/#redblack) |

> 以上 13 个实验各自是一个独立 HTML 文件，加上首页 `index.html`，仓库共 14 个 HTML 文件。

动画实验强调「看清楚过程」：逐步播放 / 单步回退、变量与代码行号联动高亮、当前处理的子串或区间逐轮标注；B-树、B+树、红黑树三个实验室支持自己插入、删除关键字并观察分裂、合并与旋转调整。

## 源码部分

**`ProjectC/`** —— CMake 工程 `ProjectTest`，C11 标准，头文件集中在 `include/`：

- `Chapter01` 绪论：Class、Student、FileSort
- `Chapter02` 线性表：LineTable、MergeLine、SongFun、Test
- `Chapter03` 栈和队列：Stack / StackList / StackLink / DblStack、Queue / QueueList / QueueLink、NExpression
- `Chapter04` 串与数组：DSString、PatternStr、Table
- `Chapter05` 树：Tree、BinTree、Forest、Huffman、UnionFind
- `Chapter06` 图：Map、Prim、Kruskal、Dijkstra、Floyd、Aov
- `Chapter07` 查找：SortTree、Bsub、AVLTree、RBTree
- `Chapter08` 排序：InsertSort、SelectSort、HeapSort

> 注：`ProjectC/` 的 Chapter 编号按源码自身分组，与首页 `index.html` 采用的教材 12 章编号不完全对应。

编译（需 CMake ≥ 4.0.2）：

```bash
cd ProjectC
cmake -B build
cmake --build build
```

`main.c` 是测试入口，当前调用 `TestHeapSort()`；改为其他 `Test*` 函数即可运行对应实验。

**`PtojectPy/`** —— Python 版对照实现：`Chapter05`（BitTree、Tree 遍历）、`Chapter06`（Aov、Aoe 关键路径、Map、Prim、Kruskal、Dijkstra）、`Chapter07`（BTree）。入口 `main.py` 当前构造一棵 5 阶 B 树并插入 6–11。

```bash
python PtojectPy/main.py
```

## 本地运行网页

网页全部是静态单文件，不需要安装依赖或构建：

- **最简单**：双击根目录 `index.html`；或直接双击 `DataStructLab/` 下任意一个 HTML。
- **推荐**（与线上行为一致，避免 `file://` 的限制）：

```bash
python -m http.server 8123
# 打开 http://127.0.0.1:8123/
```

部分预览面板不允许嵌套页面，遇到空白时点右上角「新窗口打开」，或直接用上面的本地服务 / GitHub Pages。

## 新增一个实验

1. 把新的单文件 HTML 放进 `DataStructLab/`。
2. 在 `index.html` 的 `EXPERIMENTS` 数组里加一条：`{id, file, title, ch, point, tags}`，其中 `ch` 对应 `CHAPTERS` 里的章号，`id` 就是分享链接的 hash。
3. 提交到 `main` 分支，GitHub Pages 会自动更新（`.nojekyll` 保证文件名不被 Jekyll 处理）。

## 技术栈

HTML / CSS / 原生 JavaScript（全部内联在单文件页面里）· C11 + CMake · Python 3 · GitHub Pages

---

以教材章节为骨架、以可视化动画为抓手整理的学习笔记，持续补充中。
