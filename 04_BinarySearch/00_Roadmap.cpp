/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           BINARY SEARCH ROADMAP                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 20)
 *  ✔ 00 → 04 = theory,  05 → 20 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example (search picture) → HOW TO IDENTIFY (WHY
 *        BINARY SEARCH?) → Approaches table → Dry run → code blocks
 *  ✔ Read DSA/Array first
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *     Classic search in a sorted array ──► lower / upper bound
 *                                                │
 *                                                ▼
 *     Search in "almost sorted" data: rotated array, peak, 2D matrix
 *                                                │
 *                                                ▼
 *     BINARY SEARCH ON THE ANSWER  (the interview favourite)
 *        "minimum speed", "minimum days", "minimize the maximum"
 *                                                │
 *                                                ▼
 *     Hard: median of two sorted arrays (search on a partition)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 04)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp           idea, picture, code, overflow, loop
 *                                 styles, why O(log n), where NOT
 *   02_STL_BinarySearch.cpp       binary_search, lower_bound,
 *                                 upper_bound, equal_range,
 *                                 partition_point
 *   03_BinarySearchOnAnswer.cpp   monotonic yes/no function, template,
 *                                 min / max feasible value
 *   04_HowToIdentifyBinarySearch  signals, decision flow, templates
 *     .cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (05 → 20)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : CLASSIC / BOUNDS
 *   ────────────────────────
 *   05_BinarySearch.cpp                  find target index
 *   06_FirstAndLastPosition.cpp          lower + upper bound
 *   07_SearchInsertPosition.cpp          lower bound
 *   08_SqrtX.cpp                         last mid with mid² <= x
 *
 *   PATTERN 2 : MODIFIED SORTED ARRAYS
 *   ────────────────────────
 *   09_SearchRotatedArray.cpp            which half is sorted?
 *   10_FindMinRotatedArray.cpp           compare with right end
 *   11_FindPeakElement.cpp               go uphill
 *   12_SingleElementSortedArray.cpp      even / odd index pairs
 *   13_Search2DMatrix.cpp                matrix as one sorted array
 *   19_KthMissingPositive.cpp            missing count at index
 *
 *   PATTERN 3 : BINARY SEARCH ON THE ANSWER
 *   ────────────────────────
 *   14_KokoEatingBananas.cpp             minimum speed
 *   15_ShipPackagesWithinDays.cpp        minimum capacity
 *   16_SplitArrayLargestSum.cpp          minimize the maximum
 *   17_AggressiveCows.cpp                maximize the minimum gap
 *   18_MinDaysForBouquets.cpp            minimum days
 *
 *   PATTERN 4 : HARD
 *   ────────────────────────
 *   20_MedianOfTwoSortedArrays.cpp       search on the partition
 */
