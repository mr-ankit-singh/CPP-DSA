/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           TREE  —  INTRODUCTION                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a Tree?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A tree is a NON-LINEAR data structure made of NODES joined by
 *    EDGES, in a parent → child shape (like a family tree)
 *  ✔ There is ONE top node (root). Every other node has exactly ONE
 *    parent. There are NO cycles (no loops).
 *  ✔ N nodes → always exactly N - 1 edges
 *  ✔ Array, list, stack, queue are LINEAR (one after another).
 *    A tree branches → it shows HIERARCHY.
 *
 *  Real-life pictures
 *  ────────────────────────────────────────────────────────────────────────────
 *        Folders on your PC         Company chart         HTML page
 *
 *            C:                         CEO                 <html>
 *          /    \                     /     \              /      \
 *       Users  Windows             CTO       CFO       <head>   <body>
 *        /                        /   \                           |
 *      Dell                    Dev1   Dev2                       <div>
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL TERMS  (learn these once)                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                     A            ◄── root (depth 0, level 0)
 *                   /   \
 *                  B     C         ◄── depth 1
 *                 / \     \
 *                D   E     F       ◄── depth 2
 *                   /
 *                  G               ◄── depth 3, leaf
 *
 *   TERM          MEANING                              EXAMPLE
 *   ────────────  ───────────────────────────────────  ─────────────
 *   root          top node, no parent                  A
 *   parent        node just above                      B is parent of D
 *   child         node just below                      D, E are B's
 *   siblings      same parent                          D and E
 *   leaf          node with NO children                D, G, F
 *   internal      node with at least 1 child           A, B, C, E
 *   edge          link between parent and child        A─B
 *   path          nodes connected by edges             D-B-A-C
 *   ancestor      any node above on the path to root   A, B for E
 *   descendant    any node below                       D, E, G for B
 *   subtree       a node + all its descendants         B,D,E,G
 *   depth(x)      edges from ROOT down to x            depth(E) = 2
 *   height(x)     edges from x down to its DEEPEST     height(B) = 2
 *                 leaf
 *   height(tree)  height of root                       3
 *   level         depth + 1 (some books)               level(A) = 1
 *   degree        number of children                   degree(B) = 2
 *
 *  ⚠ Some books count height in NODES (leaf height = 1). LeetCode
 *    "max depth" counts nodes. Always check the question.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  BINARY TREE  —  at most 2 children                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Each node has at most 2 children: LEFT and RIGHT
 *  ✔ Most interview tree questions are about binary trees
 *
 *        struct Node {
 *            int val;
 *            Node* left;          ─►  left child  (or nullptr)
 *            Node* right;         ─►  right child (or nullptr)
 *        };
 *
 *        memory picture:
 *            ┌────┬────┬────┐
 *            │ L  │ 10 │ R  │
 *            └─┬──┴────┴──┬─┘
 *              ▼          ▼
 *        ┌───┬───┬───┐  ┌───┬───┬───┐
 *        │ ∅ │ 5 │ ∅ │  │ ∅ │ 20│ ∅ │       ∅ = nullptr
 *        └───┴───┴───┘  └───┴───┴───┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  TYPES OF BINARY TREES                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *     FULL                 COMPLETE              PERFECT
 *     (0 or 2 children)    (filled left→right)   (all levels full)
 *
 *          1                    1                      1
 *         / \                  / \                   /   \
 *        2   3                2   3                 2     3
 *           / \              / \  /                / \   / \
 *          4   5            4  5 6                4   5 6   7
 *
 *     SKEWED               BALANCED
 *     (like a list)        (|h(left) - h(right)| <= 1 everywhere)
 *
 *     1                         1
 *      \                       / \
 *       2                     2   3
 *        \                   /
 *         3                 4
 *
 *  ✔ Perfect tree with height h has 2^(h+1) - 1 nodes
 *  ✔ Height of a balanced tree = O(log N)  → FAST operations
 *  ✔ Height of a skewed tree   = O(N)      → as slow as a list
 *  ✔ Complete tree → fits in an ARRAY (that is how a heap works)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  BINARY SEARCH TREE (BST)  —  a sorted tree                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ For EVERY node: all values in left subtree < node < all values
 *    in right subtree
 *
 *               8
 *             /   \
 *            3     10            inorder (L, root, R) gives
 *           / \      \           1 3 6 8 10 14  → SORTED!
 *          1   6      14
 *
 *  ✔ Search / insert / delete = O(height) → O(log N) if balanced
 *  ✔ STL set and map are balanced BSTs (red-black trees)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHY USE A TREE?                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Data has a natural HIERARCHY (folders, org chart, HTML, JSON)
 *  ✔ FAST search + insert + delete together, and data stays sorted
 *
 *   STRUCTURE             SEARCH     INSERT     DELETE     SORTED?
 *   ────────────────────  ─────────  ─────────  ─────────  ───────
 *   unsorted array        O(N)       O(1)       O(N)       no
 *   sorted array          O(log N)   O(N)       O(N)       yes
 *   linked list           O(N)       O(1)       O(N)       no
 *   hash table            O(1) avg   O(1) avg   O(1) avg   no
 *   balanced BST          O(log N)   O(log N)   O(log N)   yes
 *
 *  ✔ BST = only structure that is fast for all 3 AND keeps order
 *    (min, max, floor, ceil, range queries, kth element)
 *  ✔ Recursion fits trees perfectly: a tree = root + 2 smaller trees
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  WHERE TO USE A TREE  (use cases)                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ File systems               → folders inside folders
 *  ✔ HTML DOM / XML / JSON      → nested tags / objects
 *  ✔ Databases                  → B-tree / B+ tree indexes
 *  ✔ STL set / map              → red-black tree
 *  ✔ Autocomplete, spell check  → Trie
 *  ✔ Compilers                  → syntax tree of code (a + b * c)
 *  ✔ Priority queue             → heap (complete binary tree)
 *  ✔ Range queries              → segment tree / Fenwick tree
 *  ✔ Decisions / AI / games     → decision tree, game tree (minimax)
 *  ✔ Networks                   → spanning tree, routing tables
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  WHERE NOT TO USE A TREE                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✘ Only need lookup by key, no order    → unordered_map (O(1))
 *  ✘ Data is small and fixed              → sorted vector + binary
 *                                           search (cache friendly)
 *  ✘ Only need FIFO / LIFO                → queue / stack
 *  ✘ Only need min or max repeatedly      → heap (simpler, faster)
 *  ✘ Items connect in cycles / many
 *    parents (roads, friends)             → GRAPH, not tree
 *  ✘ Plain BST with sorted input          → becomes a skewed list
 *                                           O(N); use set / AVL
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   8)  TREE vs GRAPH vs LIST                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE            LIST         TREE              GRAPH
 *   ─────────────────  ───────────  ────────────────  ─────────────
 *   shape              line         hierarchy         any network
 *   parents per node   1            1 (root has 0)    any number
 *   cycles             no           NO                allowed
 *   edges for N nodes  N - 1        N - 1             any
 *   root               head         yes, one          no
 *
 *  ✔ A tree is a special graph: connected + no cycles
 *  ✔ A list is a special tree: every node has only 1 child
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  A tree in C++ ->  struct Node { int val; Node *left, *right; };
│  ✔ Build the tree from the terms section by hand
│  ✔ Each node points to its children with pointers
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    char val;
    Node *left, *right;
    Node(char v) : val(v), left(nullptr), right(nullptr) {}
};

int main() {

    Node* A = new Node('A');
    A->left = new Node('B');
    A->right = new Node('C');
    A->left->left = new Node('D');
    A->left->right = new Node('E');
    A->right->right = new Node('F');
    A->left->right->left = new Node('G');

    cout << "root      : " << A->val << endl;                // A
    cout << "B's kids  : " << A->left->left->val << " "
         << A->left->right->val << endl;                     // D E
    cout << "deepest   : " << A->left->right->left->val << endl;  // G

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Height, depth, leaf count ->  the terms in code
│  ✔ height(node) = 1 + max(height(left), height(right)), null = -1
│  ✔ A leaf has no left and no right child
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    char val;
    Node *left, *right;
    Node(char v) : val(v), left(nullptr), right(nullptr) {}
};

int height(Node* n) {                       // in edges
    if (!n) return -1;
    return 1 + max(height(n->left), height(n->right));
}

int leaves(Node* n) {
    if (!n) return 0;
    if (!n->left && !n->right) return 1;
    return leaves(n->left) + leaves(n->right);
}

int depthOf(Node* n, char target, int d) {  // -1 if not found
    if (!n) return -1;
    if (n->val == target) return d;
    int l = depthOf(n->left, target, d + 1);
    if (l != -1) return l;
    return depthOf(n->right, target, d + 1);
}

int main() {

    Node* A = new Node('A');
    A->left = new Node('B');
    A->right = new Node('C');
    A->left->left = new Node('D');
    A->left->right = new Node('E');
    A->right->right = new Node('F');
    A->left->right->left = new Node('G');

    cout << "height of tree : " << height(A) << endl;         // 3
    cout << "height of B    : " << height(A->left) << endl;   // 2
    cout << "depth of E     : " << depthOf(A, 'E', 0) << endl;  // 2
    cout << "leaf count     : " << leaves(A) << endl;          // 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Why balance matters ->  same data, two shapes
│  ✔ Insert 1..7 into a plain BST in sorted order → skewed (height 6)
│  ✔ Insert in a "middle first" order → balanced (height 2)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int x) {
    if (!root) return new Node(x);
    if (x < root->val) root->left = insert(root->left, x);
    else root->right = insert(root->right, x);
    return root;
}

int height(Node* n) {
    return n ? 1 + max(height(n->left), height(n->right)) : -1;
}

int main() {

    Node* skewed = nullptr;
    for (int x : {1, 2, 3, 4, 5, 6, 7}) skewed = insert(skewed, x);

    Node* balanced = nullptr;
    for (int x : {4, 2, 6, 1, 3, 5, 7}) balanced = insert(balanced, x);

    cout << "skewed height   : " << height(skewed) << endl;     // 6
    cout << "balanced height : " << height(balanced) << endl;   // 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Where to use ->  folder tree (N-ary tree) with total size
│  ✔ A node can have MANY children → vector<Node*> children
│  ✔ Total size of a folder = own size + size of all children
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Folder {
    string name;
    int sizeMB;
    vector<Folder*> children;
    Folder(string n, int s) : name(n), sizeMB(s) {}
};

int totalSize(Folder* f) {
    int sum = f->sizeMB;
    for (Folder* c : f->children) sum += totalSize(c);
    return sum;
}

void print(Folder* f, int indent) {
    cout << string(indent * 2, ' ') << f->name << endl;
    for (Folder* c : f->children) print(c, indent + 1);
}

int main() {

    Folder* root = new Folder("C:", 0);
    Folder* users = new Folder("Users", 5);
    Folder* win = new Folder("Windows", 300);
    root->children = {users, win};
    users->children = {new Folder("Photos", 120), new Folder("Code", 40)};

    print(root, 0);
    // C:
    //   Users
    //     Photos
    //     Code
    //   Windows
    cout << "total = " << totalSize(root) << " MB" << endl;  // total = 465 MB

    return 0;
}
