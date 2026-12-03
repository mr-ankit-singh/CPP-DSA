/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    TREE ROADMAP  (Beginner → Advanced)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 36)
 *  ✔ 00 → 08 = theory,  09 → 36 = questions (one question per file)
 *  ✔ Every question file has the same parts:
 *        Problem → Example (tree picture) → HOW TO IDENTIFY (WHICH
 *        TREE PATTERN?) → Approaches table → Dry run → code blocks
 *  ✔ Before the questions, read 08_HowToIdentifyTreePattern.cpp
 *  ✔ Every file has many standalone blocks (own #include + main())
 *  ✔ Select one block  →  Ctrl + Alt + N  (Code Runner)
 *  ⚠ The whole file will NOT compile at once (many main() functions)
 *
 *  Compile:   g++ -std=c++20 file.cpp -o out
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *     Terms (root, leaf, height) ──► Binary tree ──► Build a tree
 *                                                        │
 *                                                        ▼
 *     Traversals:  Preorder │ Inorder │ Postorder │ Level order
 *                                                        │
 *                                                        ▼
 *     Recursion patterns:  "ask children, combine, return"
 *                                                        │
 *                                                        ▼
 *     BST (left < root < right) ──► STL set / map (red-black tree)
 *                                                        │
 *                                                        ▼
 *     Balanced trees (AVL) ──► Trie, Segment tree, N-ary tree
 *                                                        │
 *                                                        ▼
 *     Questions: depth │ views │ paths │ LCA │ build │ BST
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 1  →  BASICS                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FILE                          TOPIC
 *   ────────────────────────────  ────────────────────────────────────
 *   01_Introduction.cpp           what is a tree, all terms, types of
 *                                 binary trees, why use, where to use,
 *                                 where NOT, tree vs other structures
 *   02_BinaryTreeImplementation   Node struct, build by hand, build
 *     .cpp                        from level-order array, size, height,
 *                                 sum, max, search, delete whole tree
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 2  →  TRAVERSALS                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   03_Traversals.cpp             preorder, inorder, postorder
 *                                 (recursive + iterative), level order,
 *                                 Morris inorder (O(1) space)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 3  →  BINARY SEARCH TREE + STL                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   04_BinarySearchTree.cpp       insert, search, delete, min, max,
 *                                 floor, ceil, validate, sorted output
 *   05_STL_TreeContainers.cpp     set / map / multiset are BSTs,
 *                                 lower_bound, upper_bound, ordered_set
 *                                 (pbds) for kth element and rank
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 4  →  ADVANCED                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   06_BalancedTrees.cpp          why balance, AVL rotations (code),
 *                                 red-black tree rules (theory)
 *   07_SpecialTrees.cpp           N-ary tree, Trie, Segment tree,
 *                                 Fenwick tree (BIT)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 5  →  PATTERN SPOTTING  (read BEFORE questions)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   08_HowToIdentifyTreePattern   which traversal? top-down or bottom-
 *     .cpp                        up? BFS or DFS? BST trick? keyword →
 *                                 pattern table + one template each
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 6  →  QUESTIONS  (09 → 36, one question per file)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : BASIC RECURSION (bottom-up)
 *   ────────────────────────
 *   09_MaximumDepth.cpp                  height of the tree
 *   10_SameTree.cpp                      are two trees equal?
 *   11_InvertBinaryTree.cpp              mirror the tree
 *   12_SymmetricTree.cpp                 is it a mirror of itself?
 *   13_DiameterOfBinaryTree.cpp          longest path between 2 nodes
 *   14_BalancedBinaryTree.cpp            height difference <= 1?
 *   15_BinaryTreeMaxPathSum.cpp          max sum of any path
 *
 *   PATTERN 2 : LEVEL ORDER (BFS)
 *   ────────────────────────
 *   16_LevelOrderTraversal.cpp           nodes level by level
 *   17_ZigzagLevelOrder.cpp              left→right, right→left ...
 *   18_RightSideView.cpp                 last node of every level
 *   19_TopView.cpp                       what you see from above
 *   20_VerticalOrderTraversal.cpp        column by column
 *   21_MaximumWidth.cpp                  widest level
 *
 *   PATTERN 3 : PATHS + ANCESTORS (top-down)
 *   ────────────────────────
 *   22_PathSum.cpp                       root-to-leaf sum == target?
 *   23_AllRootToLeafPaths.cpp            print every path
 *   24_LowestCommonAncestor.cpp          LCA of two nodes
 *   25_AllNodesDistanceK.cpp             nodes k steps away
 *
 *   PATTERN 4 : BUILD / CHANGE THE TREE
 *   ────────────────────────
 *   26_BuildFromPreorderInorder.cpp      rebuild from 2 traversals
 *   27_SerializeDeserialize.cpp          tree ↔ string
 *   28_FlattenToLinkedList.cpp           tree → right-only chain
 *
 *   PATTERN 5 : BST
 *   ────────────────────────
 *   29_ValidateBST.cpp                   is it a real BST?
 *   30_KthSmallestInBST.cpp              kth smallest value
 *   31_LCAInBST.cpp                      LCA using BST order
 *   32_SortedArrayToBST.cpp              build a balanced BST
 *   33_InorderSuccessorBST.cpp           next bigger node
 *   34_TwoSumBST.cpp                     two nodes sum to k?
 *   35_RecoverBST.cpp                    fix 2 swapped nodes
 *
 *   PATTERN 6 : TRIE
 *   ────────────────────────
 *   36_ImplementTrie.cpp                 insert, search, startsWith
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   HOW TO SPOT THE TREE PATTERN                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   WORDS IN QUESTION                    THINK
 *   ───────────────────────────────────  ──────────────────────────────
 *   "height / depth / diameter"          postorder (bottom-up)
 *   "level / each row / view / width"    BFS with a queue
 *   "root to leaf / path from root"      preorder (top-down) + state
 *   "BST / sorted / kth smallest"        inorder gives sorted order
 *   "common ancestor"                    LCA recursion
 *   "build / construct from ..."         recursion with index ranges
 *   "prefix / words / autocomplete"      Trie
 *   "range sum / range min, updates"     Segment tree / Fenwick
 */
