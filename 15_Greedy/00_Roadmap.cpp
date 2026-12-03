/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        GREEDY + INTERVALS ROADMAP                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is greedy?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ At every step take the choice that looks BEST RIGHT NOW, never
 *    undo it, and hope it leads to the best overall answer.
 *  ✔ Fast and short (usually sort + one loop), but it is only correct
 *    when the problem has the "greedy choice property" — so the real
 *    skill is knowing WHEN greedy works (file 02).
 *
 *  Already covered in other folders
 *  ────────────────────────────────────────────────────────────────────────────
 *   TOPIC                              WHERE
 *   ─────────────────────────────────  ──────────────────────────────
 *   merge intervals                    01_Array/19
 *   gas station                        10_StackQueue/32
 *   meeting rooms II (heap)            13_Heap/31
 *   task scheduler                     13_Heap/29, 10_StackQueue/36
 *   connect ropes, IPO (heap greedy)   13_Heap/13, 13_Heap/28
 *   remove k digits (stack greedy)     10_StackQueue/20
 *   best time to buy & sell stock I    01_Array/14
 *   coin change (DP, greedy fails)     16_DP/11
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read in NUMBER order (00 → 25)
 *  ✔ 00 → 04 = theory,  05 → 25 = questions
 *  ✔ Each question: Problem → Example → HOW TO IDENTIFY (WHY GREEDY?)
 *    → step-by-step table / timeline → Approaches → code
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        greedy idea  →  WHY it works (exchange argument)
 *                │       and WHEN it fails (counter-examples)
 *                ▼
 *        simple greedy: cookies, change, jump game, candy, stocks
 *                │
 *                ▼
 *        ★ INTERVALS: sort by END → max non-overlapping
 *                     sort by START → merge / insert / rooms
 *                │
 *                ▼
 *        scheduling: jobs with deadlines, platforms, knapsack (ratio)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 04)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp            greedy vs DP vs brute force, recipe
 *   02_GreedyProofs.cpp            exchange argument, counter-examples
 *   03_IntervalsBasics.cpp         overlap test, sort by start / end,
 *                                  sweep line, timeline pictures
 *   04_HowToIdentifyGreedy.cpp     signals, keyword table, templates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (05 → 25)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : SIMPLE GREEDY CHOICES
 *   ────────────────────────
 *   05_AssignCookies.cpp                 sort both, smallest that fits
 *   06_LemonadeChange.cpp                give big notes first
 *   07_JumpGame.cpp                      farthest reach
 *   08_JumpGameII.cpp                    BFS levels by reach
 *   09_Candy.cpp                         two passes (left, right)
 *   10_BestTimeToBuySellStockII.cpp      add every rise
 *   11_TwoCityScheduling.cpp             sort by cost difference
 *   12_ValidParenthesisString.cpp        range of open counts
 *   13_HandOfStraights.cpp               smallest card starts a group
 *   14_QueueReconstruction.cpp           tallest first, insert at k
 *
 *   PATTERN 2 : ★ INTERVALS
 *   ────────────────────────
 *   15_ActivitySelection.cpp             sort by end (N meetings)
 *   16_NonOverlappingIntervals.cpp       remove = n - max kept
 *   17_MinArrowsBurstBalloons.cpp        arrow at the earliest end
 *   18_InsertInterval.cpp                before / overlap / after
 *   19_MeetingRooms.cpp                  can attend all? (sort start)
 *   20_MinimumPlatforms.cpp              sweep arrivals / departures
 *   21_IntervalListIntersections.cpp     two pointers on two lists
 *   22_PartitionLabels.cpp               last occurrence = interval end
 *
 *   PATTERN 3 : SCHEDULING / RATIO
 *   ────────────────────────
 *   23_FractionalKnapsack.cpp            best value per weight first
 *   24_JobSequencing.cpp                 max profit, latest free slot
 *   25_GreedyVsDP_CoinChange.cpp         when greedy works / fails
 */
