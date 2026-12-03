/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            PREFIX SUM  ROADMAP                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why prefix sums?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Precompute running totals ONCE in O(n) → any range sum in O(1)
 *  ✔ The same idea extends to: 2D grids, range UPDATES (difference
 *    array), counting subarrays with a hash map, prefix XOR / product
 *
 *  Already covered
 *  ────────────────────────────────────────────────────────────────────────────
 *   TOPIC                              WHERE
 *   ─────────────────────────────────  ──────────────────────────────
 *   prefix sum basics (short)          01_Array/04
 *   subarray sum equals k              01_Array/15
 *   product of array except self       01_Array/11
 *   count subarrays with XOR = k       17_BitManipulation/23
 *   binary subarrays with sum          03_SlidingWindow/16
 *   shortest subarray sum >= k         10_StackQueue/25 (prefix + deque)
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read in NUMBER order (00 → 19)
 *  ✔ 00 → 05 = theory,  06 → 19 = questions
 *  ✔ Each question: Problem → Example → HOW TO IDENTIFY (WHY PREFIX?)
 *    → prefix table / grid picture → Approaches → code
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1D prefix:  P[i] = a[0] + ... + a[i-1],  sum(l..r) = P[r+1]-P[l]
 *                │
 *                ▼
 *        2D prefix:  rectangle sum with inclusion-exclusion
 *                │
 *                ▼
 *        difference array: many range UPDATES, read once at the end
 *                │
 *                ▼
 *        ★ prefix + hash map: COUNT / LONGEST subarrays with a sum
 *          condition (works with negatives, where sliding window fails)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 05)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_PrefixSum1D.cpp             build, range query, the +1 offset
 *   02_PrefixSum2D.cpp             grid prefix, rectangle query
 *   03_DifferenceArray.cpp         range add in O(1), 1D and 2D
 *   04_PrefixWithHashMap.cpp       ★ count / longest with a map,
 *                                  remainder trick, +1/-1 trick
 *   05_HowToIdentifyPrefixSum.cpp  signals, keyword table, templates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (06 → 19)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : RANGE QUERIES
 *   ────────────────────────
 *   06_RangeSumQuery.cpp                 1D immutable
 *   07_FindPivotIndex.cpp                left sum == right sum
 *   08_RangeSumQuery2D.cpp               2D immutable
 *   15_MatrixBlockSum.cpp                2D prefix + clamping
 *   19_ProductOfLastKNumbers.cpp         prefix PRODUCT, zeros reset
 *
 *   PATTERN 2 : DIFFERENCE ARRAY (range updates)
 *   ────────────────────────
 *   13_CarPooling.cpp                    +p at start, -p at end
 *   14_CorporateFlightBookings.cpp       range add, then prefix
 *
 *   PATTERN 3 : ★ PREFIX + HASH MAP
 *   ────────────────────────
 *   09_SubarraySumsDivisibleByK.cpp      equal remainders
 *   10_ContiguousArray.cpp               0 → -1, longest sum 0
 *   11_ContinuousSubarraySum.cpp         remainder seen 2+ back
 *   12_CountNiceSubarrays.cpp            odd → 1, count sum == k
 *   16_NumSubmatricesSumTarget.cpp       fix two rows + 1D map
 *   17_LongestWellPerformingInterval.cpp +1/-1, first index of sum-1
 *   18_MinOperationsReduceXToZero.cpp    longest middle with sum S-x
 */
