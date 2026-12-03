/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              STACK + QUEUE ROADMAP  (focus: MONOTONIC STACK)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 36)
 *  ✔ 00 → 06 = theory,  07 → 36 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example → HOW TO IDENTIFY (WHY STACK / QUEUE?) →
 *        STACK STATE step by step (a table showing push / pop) →
 *        Approaches table → code blocks
 *  ✔ MONOTONIC STACK (files 04, 13 - 23) is the most asked "hard"
 *    stack pattern. Read file 04 slowly and redo its tables on paper.
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *     Stack (LIFO) │ Queue (FIFO) │ Deque (both ends)
 *                         │
 *                         ▼
 *     implement with array / linked list, STL stack / queue / deque
 *                         │
 *                         ▼
 *     Classic stack: brackets │ undo │ expression evaluation │ min stack
 *                         │
 *                         ▼
 *     ★ MONOTONIC STACK: next greater / smaller, span, histogram,
 *                        contribution counting, greedy removal
 *                         │
 *                         ▼
 *     ★ MONOTONIC DEQUE: max / min of every sliding window
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 06)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp           LIFO / FIFO pictures, operations,
 *                                 why / where / where NOT
 *   02_Implementation.cpp         stack & queue with array and linked
 *                                 list, circular queue
 *   03_STL_StackQueueDeque.cpp    std::stack, std::queue, std::deque
 *   04_MonotonicStack.cpp         ★ the idea, 4 variants (next / prev
 *                                 greater / smaller), why O(n), template
 *   05_MonotonicDeque.cpp         ★ window max / min with a deque
 *   06_HowToIdentifyStackQueue    signals, keyword table, templates
 *     .cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (07 → 36)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : CLASSIC STACK
 *   ────────────────────────
 *   07_ValidParentheses.cpp              match the last opened
 *   08_MinStack.cpp                      min in O(1)
 *   09_EvaluateRPN.cpp                   postfix expression
 *   10_QueueUsingStacks.cpp              two stacks (and stack via queue)
 *   11_DecodeString.cpp                  nested k[...]
 *   12_AsteroidCollision.cpp             collisions with the top
 *
 *   PATTERN 2 : ★ MONOTONIC STACK — next / previous greater / smaller
 *   ────────────────────────
 *   13_NextGreaterElementI.cpp           NGE + hash map
 *   14_NextGreaterElementII.cpp          circular array (loop twice)
 *   15_DailyTemperatures.cpp             distance to next warmer day
 *   16_StockSpanner.cpp                  previous greater (online)
 *   21_CarFleet.cpp                      stack of arrival times
 *   23_132Pattern.cpp                    stack from the right
 *
 *   PATTERN 3 : ★ MONOTONIC STACK — areas and contributions
 *   ────────────────────────
 *   17_LargestRectangleHistogram.cpp     prev + next smaller
 *   18_MaximalRectangle.cpp              histogram per row
 *   19_SumOfSubarrayMinimums.cpp         each element's contribution
 *
 *   PATTERN 4 : ★ MONOTONIC STACK — greedy removal
 *   ────────────────────────
 *   20_RemoveKDigits.cpp                 smallest number
 *   22_RemoveDuplicateLetters.cpp        smallest subsequence
 *
 *   PATTERN 5 : ★ MONOTONIC DEQUE + QUEUE
 *   ────────────────────────
 *   24_SlidingWindowMaximum.cpp          decreasing deque
 *   25_ShortestSubarraySumAtLeastK.cpp   prefix sums + deque
 *   35_LongestSubarrayAbsDiffLimit.cpp   max deque + min deque
 *
 *   PATTERN 6 : QUEUE  (FIFO, design, rotation, time window)
 *   ────────────────────────
 *   26_FirstNonRepeatingInStream.cpp     queue + counts
 *   27_StackUsingQueues.cpp              rotate after push
 *   28_DesignCircularQueue.cpp           front + count + % cap
 *   29_DesignCircularDeque.cpp           (front - 1 + cap) % cap
 *   30_NumberOfRecentCalls.cpp           pop expired times
 *   31_FirstNegativeInWindow.cpp         queue of useful indexes
 *   32_GasStation.cpp                    circular tour → greedy
 *   33_ReverseFirstKOfQueue.cpp          stack reverses, queue rotates
 *   34_InterleaveQueue.cpp               helper queue / stack trick
 *   36_TaskScheduler.cpp                 max-heap + cooldown queue
 */
