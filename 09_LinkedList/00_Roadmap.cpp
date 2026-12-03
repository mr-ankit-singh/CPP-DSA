/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            LINKED LIST ROADMAP                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 22)
 *  ✔ 00 → 06 = theory,  07 → 22 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example (boxes and arrows) → HOW TO IDENTIFY (WHICH
 *        LINKED LIST TECHNIQUE?) → POINTER PICTURES step by step →
 *        Approaches table → code blocks
 *  ✔ Linked list bugs are POINTER bugs. Draw boxes and arrows on paper
 *    for every question, and redraw after every pointer change.
 *  ✔ Already done elsewhere:
 *        cycle detection (Floyd)   → DSA/02_TwoPointers/12, 13
 *        merge k sorted lists      → DSA/13_Heap/22
 *        reverse recursively       → DSA/Recursion (pattern)
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *     Node = value + pointer ──► singly list (head → ... → nullptr)
 *                                        │
 *                                        ▼
 *     insert / delete / search / traverse (no index!)
 *                                        │
 *                                        ▼
 *     doubly list (prev + next) │ circular list │ STL list
 *                                        │
 *                                        ▼
 *     TECHNIQUES: dummy node │ slow / fast │ reverse │ gap of n │
 *                 merge │ hash map of nodes
 *                                        │
 *                                        ▼
 *     Questions: reverse │ middle │ merge │ k-group │ LRU cache
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 06)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp           what, memory picture, list vs array,
 *                                 why / where / where NOT
 *   02_SinglyLinkedList.cpp       Node, traverse, insert (head / tail /
 *                                 middle), delete, search, length,
 *                                 full class with destructor
 *   03_DoublyAndCircular.cpp      prev pointers, insert / delete in
 *                                 O(1), circular list, Josephus
 *   04_STL_List.cpp               std::list, std::forward_list, splice,
 *                                 when to use them
 *   05_LinkedListTechniques.cpp   dummy node, slow / fast, reverse,
 *                                 n-gap, merge, split — with pictures
 *   06_HowToIdentifyTechnique     signals, keyword table, templates
 *     .cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (07 → 22)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : REVERSAL
 *   ────────────────────────
 *   07_ReverseLinkedList.cpp             3 pointers prev / cur / next
 *   20_ReverseNodesInKGroup.cpp          reverse blocks of k
 *   22_SwapNodesInPairs.cpp              k-group with k = 2
 *
 *   PATTERN 2 : SLOW / FAST
 *   ────────────────────────
 *   08_MiddleOfLinkedList.cpp            fast moves 2, slow moves 1
 *   11_PalindromeLinkedList.cpp          middle + reverse half
 *   14_ReorderList.cpp                   middle + reverse + merge
 *
 *   PATTERN 3 : TWO POINTERS WITH A GAP / TWO LISTS
 *   ────────────────────────
 *   10_RemoveNthFromEnd.cpp              gap of n
 *   12_IntersectionOfTwoLists.cpp        switch heads trick
 *   15_RotateList.cpp                    make a ring, cut
 *
 *   PATTERN 4 : DUMMY NODE + BUILD A NEW LIST
 *   ────────────────────────
 *   09_MergeTwoSortedLists.cpp           dummy + tail
 *   13_AddTwoNumbers.cpp                 digit by digit + carry
 *   16_OddEvenLinkedList.cpp             two chains, join
 *   17_RemoveDuplicatesSortedList.cpp    skip equal neighbours
 *   18_SortList.cpp                      merge sort on a list
 *
 *   PATTERN 5 : HASH MAP + DESIGN
 *   ────────────────────────
 *   19_CopyListWithRandomPointer.cpp     old → new node map
 *   21_LRUCache.cpp                      hash map + doubly list
 */
