/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          SLIDING WINDOW ROADMAP                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 16)
 *  ✔ 00 → 02 = theory,  03 → 16 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example (window picture) → HOW TO IDENTIFY (WHY
 *        SLIDING WINDOW?) → Approaches table → Dry run → code blocks
 *  ✔ Read DSA/Array and DSA/TwoPointers first
 *
 *
 *  The 2 kinds of windows
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   1) FIXED size k  (window always has exactly k elements)
 *
 *        [ 2   1   5   1   3   2 ]      k = 3
 *          └─────────┘                  sum = 8
 *              └─────────┘              add 1, remove 2 → sum = 7
 *                  └─────────┘          add 3, remove 1 → sum = 9
 *
 *   2) VARIABLE size  (grow r; shrink l while the window is invalid)
 *
 *        [ a   b   c   a   b   c   b   b ]   longest with no repeat
 *          l ─────────► r
 *          grow until a repeat appears, then move l past it
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 02)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp           what, why, fixed vs variable window,
 *                                 the "at most K" trick, where NOT
 *   02_HowToIdentifySlidingWindow signals, decision flow, templates
 *     .cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (03 → 16)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FIXED WINDOW
 *   ────────────────────────
 *   03_MaxSumSubarrayOfSizeK.cpp         basic fixed window
 *   04_FirstNegativeInWindow.cpp         window + queue
 *   05_FindAllAnagrams.cpp               window of letter counts
 *   09_PermutationInString.cpp           same idea, true / false
 *   15_MaxPointsFromCards.cpp            take from ends = window inside
 *
 *   VARIABLE WINDOW — LONGEST
 *   ────────────────────────
 *   06_LongestSubstringNoRepeat.cpp      no repeating characters
 *   08_LongestRepeatingCharReplace.cpp   at most k changes
 *   10_MaxConsecutiveOnesIII.cpp         at most k zeros
 *   11_FruitIntoBaskets.cpp              at most 2 distinct
 *   12_LongestSubstringKDistinct.cpp     at most k distinct
 *
 *   VARIABLE WINDOW — SHORTEST
 *   ────────────────────────
 *   07_MinSizeSubarraySum.cpp            sum >= target
 *   13_MinimumWindowSubstring.cpp        contains all of t
 *
 *   COUNTING  ("exactly K" = atMost(K) - atMost(K-1))
 *   ────────────────────────
 *   14_SubarraysWithKDistinct.cpp        exactly k distinct
 *   16_BinarySubarraysWithSum.cpp        exactly sum goal
 *
 *  ✔ Sliding window MAXIMUM (deque) is in DSA/13_Heap/34
 */
