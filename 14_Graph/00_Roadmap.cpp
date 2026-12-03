/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   GRAPH ROADMAP  (Beginner → Advanced)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 33)
 *  ✔ 00 → 11 = theory,  12 → 33 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example (graph / grid picture) → HOW TO IDENTIFY
 *        (WHY GRAPH? WHICH ALGORITHM?) → Approaches table → Dry run
 *        → code blocks from brute force to best
 *  ✔ Before the questions, read 11_HowToIdentifyGraph.cpp
 *  ✔ Every file has many standalone blocks (own #include + main())
 *  ✔ Select one block  →  Ctrl + Alt + N  (Code Runner)
 *  ⚠ The whole file will NOT compile at once (many main() functions)
 *  ✔ Read DSA/Tree first: a tree is a special graph
 *
 *  Compile:   g++ -std=c++20 file.cpp -o out
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *     Terms (vertex, edge, degree) ──► Representation (adj list)
 *                                                │
 *                                                ▼
 *     Traversal:     BFS (queue)    │    DFS (recursion / stack)
 *                                                │
 *                                                ▼
 *     Uses:  components │ cycle │ bipartite │ topological sort
 *                                                │
 *                                                ▼
 *     Shortest path:  BFS │ 0-1 BFS │ Dijkstra │ Bellman-Ford │ Floyd
 *                                                │
 *                                                ▼
 *     DSU (union-find) ──► MST (Kruskal, Prim)
 *                                                │
 *                                                ▼
 *     Advanced:  bridges │ articulation points │ SCC (Kosaraju)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 1  →  BASICS                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FILE                          TOPIC
 *   ────────────────────────────  ────────────────────────────────────
 *   01_Introduction.cpp           what is a graph, all terms, types,
 *                                 why use, where to use, where NOT,
 *                                 graph vs tree
 *   02_Representation.cpp         adjacency matrix, adjacency list,
 *                                 edge list, weighted, grid as a graph
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 2  →  TRAVERSALS                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   03_BFS.cpp                    BFS, levels, shortest path in an
 *                                 unweighted graph, BFS on a grid
 *   04_DFS.cpp                    recursive + iterative DFS, connected
 *                                 components, DFS on a grid
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 3  →  CLASSIC ALGORITHMS                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   05_CycleDetection.cpp         undirected (BFS / DFS / parent),
 *                                 directed (colours / Kahn)
 *   06_TopologicalSort.cpp        Kahn's BFS, DFS + stack
 *   07_ShortestPath.cpp           BFS, 0-1 BFS, Dijkstra, Bellman-Ford,
 *                                 Floyd-Warshall, which one when
 *   08_DisjointSetUnion.cpp       union-find, path compression, union
 *                                 by rank / size
 *   09_MinimumSpanningTree.cpp    Kruskal (sort + DSU), Prim (heap)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 4  →  ADVANCED                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   10_AdvancedGraphs.cpp         bipartite check, bridges, articulation
 *                                 points (Tarjan), SCC (Kosaraju)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 5  →  PATTERN SPOTTING  (read BEFORE questions)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   11_HowToIdentifyGraph.cpp     hidden graphs, keyword → algorithm,
 *                                 decision flow, templates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 6  →  QUESTIONS  (12 → 33, one question per file)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : GRID DFS / BFS
 *   ────────────────────────
 *   12_NumberOfIslands.cpp               count land groups
 *   13_FloodFill.cpp                     paint a connected area
 *   14_RottingOranges.cpp                multi-source BFS, time
 *   21_SurroundedRegions.cpp             capture regions not at border
 *   22_ZeroOneMatrix.cpp                 distance to nearest 0
 *   32_PacificAtlantic.cpp               reverse flow from both oceans
 *
 *   PATTERN 2 : CONNECTED COMPONENTS / CLONE
 *   ────────────────────────
 *   15_NumberOfProvinces.cpp             count friend circles
 *   16_CloneGraph.cpp                    deep copy a graph
 *   17_IsGraphBipartite.cpp              2-colouring
 *
 *   PATTERN 3 : TOPOLOGICAL SORT / DIRECTED CYCLE
 *   ────────────────────────
 *   18_CourseSchedule.cpp                can you finish all courses?
 *   19_CourseScheduleII.cpp              give a valid order
 *   20_AlienDictionary.cpp               letter order from words
 *   31_EventualSafeStates.cpp            nodes not in / leading to cycles
 *
 *   PATTERN 4 : SHORTEST PATH
 *   ────────────────────────
 *   23_WordLadder.cpp                    BFS on words
 *   24_ShortestPathBinaryMatrix.cpp      BFS on 8 directions
 *   25_PathWithMinimumEffort.cpp         Dijkstra on a grid
 *   26_CheapestFlightsKStops.cpp         Bellman-Ford with limit
 *   33_FindTheCityFloyd.cpp              all-pairs (Floyd-Warshall)
 *
 *   PATTERN 5 : DSU / MST
 *   ────────────────────────
 *   27_RedundantConnection.cpp           edge that makes a cycle
 *   28_AccountsMerge.cpp                 merge by shared emails
 *   29_MinCostConnectPoints.cpp          MST on points
 *
 *   PATTERN 6 : ADVANCED
 *   ────────────────────────
 *   30_CriticalConnections.cpp           bridges (Tarjan)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   HOW TO SPOT A GRAPH QUESTION                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   WORDS IN QUESTION                    THINK
 *   ───────────────────────────────────  ──────────────────────────────
 *   grid of '1'/'0', islands, regions    DFS / BFS on the grid
 *   "minimum steps / moves", all cost 1  BFS
 *   "spreads every minute" from many     multi-source BFS
 *   prerequisites, dependencies, order   topological sort
 *   "minimum cost / time", weights >= 0  Dijkstra
 *   negative weights / at most K edges   Bellman-Ford
 *   "connected?", groups, merge          DSU or DFS components
 *   "connect all with minimum cost"      MST (Kruskal / Prim)
 *   "two groups, no conflict"            bipartite (2 colours)
 *   "critical edge / single failure"     bridges (Tarjan)
 */
