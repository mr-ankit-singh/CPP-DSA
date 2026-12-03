/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     RECURSION + BACKTRACKING ROADMAP                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 23)
 *  ✔ 00 → 07 = theory,  08 → 23 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example → HOW TO IDENTIFY (WHY RECURSION /
 *        BACKTRACKING?) → RECURSION TREE picture → Approaches table →
 *        code blocks
 *  ✔ The pictures are the most important part. Draw the tree yourself
 *    on paper for small inputs — that is how recursion "clicks".
 *  ✔ Next folder: DSA/DP (DP = recursion + remembering answers)
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *     Function calls itself ──► base case + smaller problem
 *                                        │
 *                                        ▼
 *     CALL STACK: how the computer remembers each call
 *                                        │
 *                                        ▼
 *     Patterns:  linear │ tree (2+ calls) │ divide & conquer │
 *                pick / not-pick
 *                                        │
 *                                        ▼
 *     BACKTRACKING: choose ──► explore ──► un-choose
 *                                        │
 *                                        ▼
 *     Subsets │ permutations │ combinations │ board puzzles
 *                                        │
 *                                        ▼
 *     Repeated subproblems? ──► memoization ──► DP folder
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 07)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp           what, base case, why / where / where
 *                                 NOT, recursion vs loop
 *   02_HowRecursionWorks.cpp      call stack frame by frame, return
 *                                 values flowing back, stack overflow
 *   03_RecursionPatterns.cpp      head / tail, parameter vs return,
 *                                 linear, tree, divide & conquer
 *   04_Backtracking.cpp           choose-explore-unchoose, decision
 *                                 tree, pruning, the template
 *   05_SubsetsPermutations        pick / not-pick tree, swap tree,
 *     Combinations.cpp            used[] tree, handling duplicates
 *   06_RecursionComplexity.cpp    recursion tree method, branches^depth
 *   07_HowToIdentifyRecursion     signals, decision flow, templates
 *     .cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (08 → 23)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : PURE RECURSION
 *   ────────────────────────
 *   08_PowXN.cpp                         fast power, halve the problem
 *   09_FibonacciNumber.cpp               tree recursion → why memo
 *   10_TowerOfHanoi.cpp                  trust the recursion
 *   11_MergeSort.cpp                     divide and conquer
 *
 *   PATTERN 2 : SUBSETS / COMBINATIONS (pick or not pick)
 *   ────────────────────────
 *   12_Subsets.cpp                       all subsets
 *   13_SubsetsII.cpp                     with duplicates
 *   15_CombinationSum.cpp                reuse allowed
 *   16_CombinationSumII.cpp              each once, no dup combos
 *
 *   PATTERN 3 : PERMUTATIONS / BUILD A STRING
 *   ────────────────────────
 *   14_Permutations.cpp                  all orders
 *   17_LetterCombinationsPhone.cpp       one choice per digit
 *   18_GenerateParentheses.cpp           choices with rules
 *   19_PalindromePartitioning.cpp        cut positions
 *
 *   PATTERN 4 : BOARD / GRID BACKTRACKING
 *   ────────────────────────
 *   20_WordSearch.cpp                    DFS + mark + unmark
 *   21_NQueens.cpp                       place row by row
 *   22_SudokuSolver.cpp                  fill cell by cell
 *   23_RatInAMaze.cpp                    all paths in a grid
 */
