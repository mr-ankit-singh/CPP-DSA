/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              SORTING ROADMAP                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why study sorting?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ "Sort first" turns many problems easy: duplicates sit together,
 *    two pointers work, greedy has an order, binary search works
 *  ✔ Merge sort and quick sort are THE examples of divide and conquer,
 *    and their ideas come back in questions (count inversions,
 *    quickselect for kth largest)
 *  ✔ Interviews ask: stable or not? in place? worst case? when is
 *    O(n) sorting possible?
 *
 *  Already covered
 *  ────────────────────────────────────────────────────────────────────────────
 *   TOPIC                              WHERE
 *   ─────────────────────────────────  ──────────────────────────────
 *   merge sort (recursion view)        08_Recursion/11
 *   heap sort                          13_Heap/03
 *   sort colors (Dutch flag)           02_TwoPointers/08
 *   count inversions (merge sort)      01_Array/26
 *   sort a linked list                 09_LinkedList/18
 *   kth largest with a heap            13_Heap/10 (here: quickselect)
 *   sort by frequency                  13_Heap/16
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read in NUMBER order (00 → 19)
 *  ✔ 00 → 07 = theory (every algorithm traced step by step),
 *    08 → 19 = questions
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        O(n²) simple sorts: bubble, selection, insertion
 *                │       (insertion = best for small / nearly sorted)
 *                ▼
 *        ★ O(n log n): merge sort (stable, extra memory)
 *                      quick sort (in place, fast, O(n²) worst)
 *                      heap sort  (in place, not stable)
 *                │
 *                ▼
 *        O(n + k) non-comparison: counting, radix, bucket
 *                │
 *                ▼
 *        std::sort + custom comparators → most questions
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 07)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp            stable, in place, comparison bound
 *                                  O(n log n), comparison table
 *   02_BasicSorts.cpp              bubble, selection, insertion traces
 *   03_MergeSort.cpp               ★ split, merge, recursion tree
 *   04_QuickSort.cpp               ★ Lomuto / Hoare partition, pivot
 *                                  choice, quickselect
 *   05_CountingRadixBucket.cpp     O(n + k) sorts
 *   06_STL_SortAndComparators.cpp  sort, stable_sort, partial_sort,
 *                                  nth_element, lambdas, rules
 *   07_HowToIdentifySorting.cpp    signals, keyword table, templates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (08 → 19)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : IMPLEMENT / CHOOSE THE ALGORITHM
 *   ────────────────────────
 *   08_SortAnArray.cpp                   merge / heap / counting
 *   09_KthLargestQuickselect.cpp         partition until index k
 *   10_MaximumGap.cpp                    bucket / pigeonhole
 *
 *   PATTERN 2 : ★ CUSTOM COMPARATOR
 *   ────────────────────────
 *   11_LargestNumber.cpp                 a+b > b+a
 *   12_RelativeSortArray.cpp             rank map / counting
 *   13_CustomSortString.cpp              order string as rank
 *   14_SortArrayByParityII.cpp           place by index parity
 *
 *   PATTERN 3 : SORT, THEN SCAN
 *   ────────────────────────
 *   15_HIndex.cpp                        sort desc / counting
 *   16_MinimumAbsoluteDifference.cpp     only neighbours matter
 *
 *   PATTERN 4 : ★ MERGE SORT TRICKS
 *   ────────────────────────
 *   17_ReversePairs.cpp                  count during merge
 *   18_CountSmallerAfterSelf.cpp         merge sort with indexes
 *
 *   PATTERN 5 : OPERATION-LIMITED SORTING
 *   ────────────────────────
 *   19_PancakeSorting.cpp                bring max to top, flip down
 */
