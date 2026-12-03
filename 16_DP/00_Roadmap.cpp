/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        DYNAMIC PROGRAMMING ROADMAP                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read DSA/Recursion FIRST. DP = recursion + remembering answers.
 *  ✔ Read the files in NUMBER order (00 → 27)
 *  ✔ 00 → 05 = theory,  06 → 27 = questions (one question per file)
 *  ✔ Every question file has the SAME journey:
 *        Problem → Example → HOW TO IDENTIFY (WHY DP?) →
 *        STATE + RECURRENCE (in words and pictures) → recursion tree →
 *        DP TABLE filled step by step → code:
 *            1) plain recursion   (correct but slow)
 *            2) memoization       (top-down)
 *            3) tabulation        (bottom-up table)
 *            4) space optimized   (keep only what is needed)
 *  ✔ Write the 4 versions yourself in that order. After 10 questions
 *    you will see that the table is just the recursion turned around.
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *     recursion with REPEATED calls ──► memo (cache answers)
 *                                              │
 *                                              ▼
 *     tabulation: fill answers from small to big in a table
 *                                              │
 *                                              ▼
 *     space optimization: keep only the last row / last 2 values
 *                                              │
 *                                              ▼
 *     patterns:  1D │ grid │ knapsack │ strings (LCS) │ LIS │
 *                intervals │ state machine
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 05)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp           what is DP, overlapping subproblems,
 *                                 optimal substructure, why / where /
 *                                 where NOT, DP vs greedy vs D&C
 *   02_MemoizationVsTabulation    top-down vs bottom-up vs space opt,
 *     .cpp                        side by side with pictures
 *   03_HowToSolveAnyDP.cpp        the 5-step recipe: state, choices,
 *                                 recurrence, base case, order
 *   04_DPPatterns.cpp             table shapes of every pattern
 *   05_HowToIdentifyDP.cpp        signals, keyword table, templates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (06 → 27)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : 1D DP  (dp[i] from a few previous values)
 *   ────────────────────────
 *   06_ClimbingStairs.cpp                ways = dp[i-1] + dp[i-2]
 *   07_FrogJump.cpp                      min cost of jumps
 *   08_HouseRobber.cpp                   take or skip
 *   09_HouseRobberII.cpp                 circle → two runs
 *   10_DecodeWays.cpp                    1 or 2 digits
 *   11_CoinChange.cpp                    min coins
 *   12_CoinChangeII.cpp                  count ways (order free)
 *   13_LongestIncreasingSubsequence.cpp  dp[i] = best ending at i
 *   14_WordBreak.cpp                     can split at j?
 *
 *   PATTERN 2 : GRID DP
 *   ────────────────────────
 *   15_UniquePaths.cpp                   from top + from left
 *   16_MinimumPathSum.cpp                min of top / left
 *   17_MaximalSquare.cpp                 min of 3 neighbours + 1
 *
 *   PATTERN 3 : KNAPSACK
 *   ────────────────────────
 *   18_01Knapsack.cpp                    take or skip with capacity
 *   19_PartitionEqualSubsetSum.cpp       subset sum = total / 2
 *   20_TargetSum.cpp                     +/- → subset count
 *   21_RodCutting.cpp                    unbounded knapsack
 *
 *   PATTERN 4 : STRINGS (two indexes i, j)
 *   ────────────────────────
 *   22_LongestCommonSubsequence.cpp      match → diagonal + 1
 *   23_LongestPalindromicSubsequence.cpp LCS with the reverse
 *   24_EditDistance.cpp                  insert / delete / replace
 *   25_LongestPalindromicSubstring.cpp   expand / dp[i][j]
 *
 *   PATTERN 5 : STATE MACHINE + INTERVALS
 *   ────────────────────────
 *   26_StockWithCooldown.cpp             hold / sold / rest states
 *   27_MatrixChainMultiplication.cpp     try every split k
 */
