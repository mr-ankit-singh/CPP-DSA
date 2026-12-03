/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              ARRAY + HASHING ROADMAP  (Beginner → Advanced)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 26)
 *  ✔ 00 → 06 = theory,  07 → 26 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example (array picture) → HOW TO IDENTIFY (WHICH
 *        ARRAY TECHNIQUE?) → Approaches table → Dry run → code blocks
 *  ✔ Before the questions, read 06_HowToIdentifyArrayTechnique.cpp
 *  ✔ Every file has many standalone blocks (own #include + main())
 *  ✔ Select one block  →  Ctrl + Alt + N  (Code Runner)
 *  ✔ Next folders: TwoPointers → SlidingWindow → BinarySearch
 *    (all three work ON arrays, so read this folder first)
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *     Array basics (index, memory) ──► vector + STL algorithms
 *                                              │
 *                                              ▼
 *     Hashing (unordered_map / set) ──► count, lookup in O(1)
 *                                              │
 *                                              ▼
 *     Prefix sum ──► range sum in O(1), subarray sum = k
 *                                              │
 *                                              ▼
 *     Techniques: Kadane │ Boyer-Moore │ reversal │ Dutch flag │
 *                 in-place marking │ matrix traversal
 *                                              │
 *                                              ▼
 *     Questions ──► then Two Pointers, Sliding Window, Binary Search
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 06)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FILE                                TOPIC
 *   ──────────────────────────────────  ───────────────────────────────
 *   01_Introduction.cpp                 what is an array, memory, index,
 *                                       complexity, why / where / where
 *                                       NOT, array vs other structures
 *   02_STL_VectorAndAlgorithms.cpp      vector ops, sort, reverse, find,
 *                                       accumulate, max_element, 2D
 *   03_Hashing.cpp                      unordered_map / set, frequency
 *                                       count, "seen before?" trick
 *   04_PrefixSum.cpp                    prefix sum, range sum, 2D prefix,
 *                                       difference array
 *   05_CommonTechniques.cpp             Kadane, Boyer-Moore, reversal,
 *                                       Dutch flag, index marking,
 *                                       matrix traversal
 *   06_HowToIdentifyArrayTechnique.cpp  keyword → technique table +
 *                                       templates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (07 → 26, one question per file)                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : HASHING
 *   ────────────────────────
 *   07_TwoSum.cpp                        pair with sum = target
 *   08_ContainsDuplicate.cpp             any value twice?
 *   09_ValidAnagram.cpp                  same letters?
 *   10_GroupAnagrams.cpp                 group words by letters
 *   12_LongestConsecutiveSequence.cpp    longest run 1,2,3,...
 *
 *   PATTERN 2 : PREFIX / SUFFIX
 *   ────────────────────────
 *   11_ProductExceptSelf.cpp             product without division
 *   15_SubarraySumEqualsK.cpp            prefix sum + hash map
 *
 *   PATTERN 3 : KADANE / ONE PASS
 *   ────────────────────────
 *   13_MaximumSubarray.cpp               best subarray sum
 *   14_BestTimeToBuySellStock.cpp        min so far + profit
 *   25_MaximumProductSubarray.cpp        Kadane with min and max
 *   16_MajorityElement.cpp               Boyer-Moore voting
 *
 *   PATTERN 4 : IN-PLACE TRICKS
 *   ────────────────────────
 *   17_RotateArray.cpp                   reversal trick
 *   18_NextPermutation.cpp               next bigger arrangement
 *   24_FirstMissingPositive.cpp          index as a hash
 *   26_CountInversions.cpp               merge sort counting
 *
 *   PATTERN 5 : INTERVALS + MATRIX
 *   ────────────────────────
 *   19_MergeIntervals.cpp                sort + merge
 *   20_SetMatrixZeroes.cpp               first row/col as markers
 *   21_SpiralMatrix.cpp                  4 boundaries
 *   22_RotateImage.cpp                   transpose + reverse
 *   23_PascalsTriangle.cpp               build row from row
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   HOW TO SPOT THE TECHNIQUE                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   WORDS IN QUESTION                    THINK
 *   ───────────────────────────────────  ──────────────────────────────
 *   "pair / two numbers sum to"          hash map (unsorted) or two
 *                                        pointers (sorted)
 *   "duplicate / seen before / count"    hash set / hash map
 *   "subarray sum = k" (with negatives)  prefix sum + hash map
 *   "maximum subarray"                   Kadane
 *   "more than n/2 times"                Boyer-Moore voting
 *   "range sum, many queries"            prefix sum
 *   "in place, O(1) space"               reversal / swapping / marking
 *   "1..n values, missing / duplicate"   index as hash (mark negative)
 *   "overlapping intervals"              sort by start + merge
 */
