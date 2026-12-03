<div align="center">

# 🧮 DSA in C++ — Pattern-wise Notes & Questions

### 17 topics · 116 theory files · 332 solved questions — every question explains *WHY* the technique fits

![C++](https://img.shields.io/badge/Language-C%2B%2B20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Files](https://img.shields.io/badge/Files-448-brightgreen?style=for-the-badge)
![Level](https://img.shields.io/badge/Level-Beginner%20to%20Advanced-orange?style=for-the-badge)

</div>

---

## 📖 About

Data Structures & Algorithms in C++, organised **by pattern** and **in study order**.
Each topic folder has two parts:

- 📘 **Theory files** (`00_Roadmap` … `HowToIdentify…`) — concepts, templates, ASCII pictures, and a
  "how to identify this pattern" guide
- 🧩 **Question files** — one question per file:
  **Problem → Example → How to identify (WHY this technique?) → Approaches table → Dry run →
  Approach 1 … N** (brute force → best), with step-by-step tables and pictures

Every program is standalone (its own `main()`) and was compiled and run with `g++ -std=c++20`.
Explanations are in easy English with a little Hinglish.

---

## 🗂️ Topics (read in this order)

| # | Folder | Theory | Questions | Highlights |
|---|---|---|---|---|
| 01 | `01_Array` | 00–06 | 07–26 | Kadane, Dutch flag, rotations, inversions |
| 02 | `02_TwoPointers` | 00–02 | 03–17 | opposite ends, same direction, 3Sum |
| 03 | `03_SlidingWindow` | 00–02 | 03–16 | fixed & variable windows |
| 04 | `04_BinarySearch` | 00–04 | 05–20 | lower/upper bound, binary search on answer |
| 05 | `05_PrefixSum` | 00–05 | 06–19 | 1D, 2D, difference array, prefix + hash map |
| 06 | `06_Sorting` | 00–07 | 08–19 | every algorithm, merge-sort counting |
| 07 | `07_Strings` | 00–07 | 08–25 | KMP, Z, Rabin-Karp, hashing |
| 08 | `08_Recursion` | 00–07 | 08–23 | backtracking, subsets, permutations |
| 09 | `09_LinkedList` | 00–06 | 07–22 | dummy node, reverse, slow/fast, merge |
| 10 | `10_StackQueue` | 00–06 | 07–36 | monotonic stack & deque, queue problems |
| 11 | `11_Tree` | 00–08 | 09–36 | traversals, BST, LCA, views, serialization |
| 12 | `12_Trie` | 00–03 | 04–15 | prefix search, XOR trie, word break |
| 13 | `13_Heap` | 00–07 | 08–37 | top-K, two heaps, K-way merge, scheduling |
| 14 | `14_Graph` | 00–11 | 12–33 | BFS/DFS, topo sort, DSU, Dijkstra, MST, Floyd |
| 15 | `15_Greedy` | 00–04 | 05–25 | exchange-argument proofs, intervals |
| 16 | `16_DP` | 00–05 | 06–27 | recursion → memo → tabulation → space-optimised |
| 17 | `17_BitManipulation` | 00–09 | 10–35 | XOR tricks, bitmasks, bitmask DP |

> Start every folder at `00_Roadmap.cpp`, finish the theory with the **HowToIdentify** file,
> then solve the questions in number order.

---

## 🚀 How to Use

1. **Clone**
   ```bash
   git clone https://github.com/mr-ankit-singh/CPP-DSA.git
   cd CPP-DSA
   ```

2. **Run one block** — files contain several approaches, each a complete program.
   Select one block in VS Code and press `Ctrl + Alt + N` (Code Runner), or copy it to a file:
   ```bash
   g++ -std=c++20 -Wall -Wextra block.cpp -o block
   ./block
   ```

3. **Practice tip** — read the problem and the "How to identify" section, try it yourself,
   then compare with the approaches from brute force to optimal.

---

## 🔗 Related Repos

- [CPP](https://github.com/mr-ankit-singh/CPP) — core C++ notes
- [CPP-OOPs](https://github.com/mr-ankit-singh/CPP-OOPs) — Object-Oriented Programming
- [Standard-Template-Library-C-](https://github.com/mr-ankit-singh/Standard-Template-Library-C-) — STL containers & algorithms (used heavily here)
- [CPP-Design-Patterns](https://github.com/mr-ankit-singh/CPP-Design-Patterns) — principles & patterns

---

<div align="center">

**Happy Coding! 🚀**

</div>
