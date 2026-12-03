/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           TWO POINTERS ROADMAP                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 17)
 *  ✔ 00 → 02 = theory,  03 → 17 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example (pointer picture) → HOW TO IDENTIFY (WHY
 *        TWO POINTERS?) → Approaches table → Dry run → code blocks
 *  ✔ Read DSA/Array first. Next: SlidingWindow (a special kind of
 *    two pointers) and BinarySearch.
 *
 *
 *  The 3 kinds of two pointers
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   1) OPPOSITE ENDS  (l from left, r from right, move inward)
 *
 *        [ 1   3   4   6   8   11 ]
 *          ▲                    ▲
 *          l ──►            ◄── r
 *
 *   2) SAME DIRECTION  (slow / fast, or read / write)
 *
 *        [ 0   1   0   3   12 ]
 *          ▲   ▲
 *        slow fast ──►
 *
 *   3) TWO ARRAYS  (one pointer in each, like merge)
 *
 *        A: [ 1   4   7 ]        B: [ 2   3   9 ]
 *             ▲                       ▲
 *             i ──►                   j ──►
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 02)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp           what, why, the 3 kinds with pictures,
 *                                 why it is correct, where NOT to use
 *   02_HowToIdentifyTwoPointers   signals, decision flow, templates
 *     .cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (03 → 17)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KIND 1 : OPPOSITE ENDS
 *   ────────────────────────
 *   03_ValidPalindrome.cpp               compare ends, skip symbols
 *   04_TwoSumII.cpp                      sorted pair with sum target
 *   09_ThreeSum.cpp                      fix one + two pointers
 *   10_ContainerWithMostWater.cpp        move the shorter wall
 *   11_TrappingRainWater.cpp             left max / right max
 *   14_SquaresOfSortedArray.cpp          biggest square at an end
 *   15_FourSum.cpp                       fix two + two pointers
 *   17_BoatsToSavePeople.cpp             heaviest + lightest
 *
 *   KIND 2 : SAME DIRECTION (read / write, slow / fast)
 *   ────────────────────────
 *   05_MoveZeroes.cpp                    write non-zeros forward
 *   06_RemoveDuplicatesSorted.cpp        write unique forward
 *   08_SortColors.cpp                    3 pointers (Dutch flag)
 *   12_LinkedListCycle.cpp               Floyd's tortoise and hare
 *   13_FindDuplicateNumber.cpp           Floyd on an array
 *
 *   KIND 3 : TWO ARRAYS / STRINGS
 *   ────────────────────────
 *   07_MergeSortedArray.cpp              fill from the back
 *   16_IsSubsequence.cpp                 walk both strings
 */
