/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HEAP ROADMAP  (Beginner → Advanced)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 37)
 *  ✔ 00 → 07 = theory,  08 → 37 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example → HOW TO IDENTIFY (WHY HEAP?) → Approaches
 *        table → Dry run → code blocks from brute force to best
 *  ✔ Before the questions, read 07_HowToIdentifyHeap.cpp carefully
 *  ✔ Every file has many standalone blocks (own #include + main())
 *  ✔ Select one block  →  Ctrl + Alt + N  (Code Runner)
 *  ⚠ The whole file will NOT compile at once (many main() functions)
 *
 *  Compile:   g++ -std=c++20 file.cpp -o out
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        Tree basics ──► Complete Binary Tree ──► Array form of tree
 *                                                       │
 *                                                       ▼
 *        Heap property (parent >= child)  ◄──── MAX / MIN heap
 *                │
 *                ▼
 *        heapify UP (insert)   +   heapify DOWN (delete)
 *                │
 *                ▼
 *        Build heap O(N)  ──►  Heap Sort  ──►  priority_queue (STL)
 *                                                        │
 *                                                        ▼
 *        Patterns:  Top-K  │  K-way merge  │  Two heaps  │  Greedy
 *                                                        │
 *                                                        ▼
 *        Graphs:  Dijkstra  │  Prim  │  (Huffman, A*)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 1  →  BASICS  (what and why)                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FILE                          TOPIC
 *   ────────────────────────────  ────────────────────────────────────
 *   01_Introduction.cpp           what is a heap, complete binary tree,
 *                                 array form, index formulas, max/min,
 *                                 why use it, where to use, where NOT,
 *                                 heap vs other data structures
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 2  →  IMPLEMENTATION  (from scratch)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   02_Implementation.cpp         heapify up, heapify down, insert,
 *                                 delete top, peek, build heap O(N),
 *                                 MaxHeap class, MinHeap class,
 *                                 generic heap with comparator
 *   03_HeapSort.cpp               heap sort step by step, dry run,
 *                                 ascending / descending, stability
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 3  →  STL  (use the built-in tools)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   04_STL_PriorityQueue.cpp      priority_queue max / min, pair,
 *                                 struct, lambda comparator, functor
 *   05_STL_HeapAlgorithms.cpp     make_heap, push_heap, pop_heap,
 *                                 sort_heap, is_heap, is_heap_until
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 4  →  ADVANCED                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   06_AdvancedHeaps.cpp          decrease-key (indexed heap), lazy
 *                                 deletion, d-ary heap, merge two
 *                                 heaps, set as a heap, quick idea of
 *                                 binomial / fibonacci heap
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 5  →  PATTERN SPOTTING  (read BEFORE questions)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   07_HowToIdentifyHeap.cpp      5 signals of a heap question, keyword
 *                                 → pattern table, decision flow, min or
 *                                 max heap rule, when NOT to use heap,
 *                                 one template code per pattern
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 6  →  QUESTIONS  (08 → 37, one question per file)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : HEAP BASICS
 *   ────────────────────────
 *   08_CheckIfArrayIsHeap.cpp            is the array a max-heap?
 *   09_ConvertMinHeapToMaxHeap.cpp       min-heap array → max-heap
 *   10_KthLargestElement.cpp             kth largest in an array
 *   11_KthSmallestElement.cpp            kth smallest in an array
 *   12_LastStoneWeight.cpp               smash two biggest stones
 *   13_ConnectRopesMinCost.cpp           join ropes with min cost
 *
 *   PATTERN 2 : TOP-K
 *   ────────────────────────
 *   14_KLargestElements.cpp              print k largest
 *   15_TopKFrequentElements.cpp          k most frequent numbers
 *   16_SortByFrequency.cpp               sort characters by frequency
 *   17_KClosestPointsToOrigin.cpp        k nearest points
 *   18_KClosestElements.cpp              k closest to x in array
 *   19_KthLargestInStream.cpp            kth largest after each add
 *
 *   PATTERN 3 : K-SORTED / K-WAY MERGE
 *   ────────────────────────
 *   20_SortKSortedArray.cpp              nearly sorted array
 *   21_MergeKSortedArrays.cpp            merge k sorted arrays
 *   22_MergeKSortedLists.cpp             merge k sorted linked lists
 *   23_KthSmallestInSortedMatrix.cpp     row + col sorted matrix
 *   24_SmallestRangeKLists.cpp           range covering k lists
 *   25_KPairsSmallestSums.cpp            k pairs with smallest sum
 *
 *   PATTERN 4 : TWO HEAPS
 *   ────────────────────────
 *   26_MedianOfDataStream.cpp            running median
 *   27_SlidingWindowMedian.cpp           median of every window
 *   28_IPO.cpp                           max capital with k projects
 *
 *   PATTERN 5 : GREEDY + HEAP
 *   ────────────────────────
 *   29_TaskScheduler.cpp                 CPU tasks with cooldown
 *   30_ReorganizeString.cpp              no two same chars adjacent
 *   31_MeetingRoomsII.cpp                min rooms needed
 *   32_MinCostToHireKWorkers.cpp         ratio + heap
 *   33_UglyNumberII.cpp                  nth ugly number
 *   34_SlidingWindowMaximum.cpp          max of every window
 *
 *   PATTERN 6 : GRAPHS
 *   ────────────────────────
 *   35_DijkstraShortestPath.cpp          shortest path, weights >= 0
 *   36_PrimsMST.cpp                      minimum spanning tree
 *   37_NetworkDelayTime.cpp              Dijkstra on a real problem
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   HOW TO SPOT A HEAP QUESTION                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   WORDS IN QUESTION                    THINK
 *   ───────────────────────────────────  ──────────────────────────────
 *   "kth largest / kth smallest"         heap of size k
 *   "top k / k most / k closest"         heap of size k
 *   "nearly sorted / k-sorted"           min-heap of size k+1
 *   "merge k sorted ..."                 min-heap of k heads
 *   "median / middle of a stream"        two heaps (max + min)
 *   "always pick smallest / biggest"     greedy + heap
 *   "shortest path, weights >= 0"        Dijkstra + min-heap
 *
 *  ✔ Trick to remember:
 *        k LARGEST  → use MIN-heap of size k (kick out small ones)
 *        k SMALLEST → use MAX-heap of size k (kick out big ones)
 */
