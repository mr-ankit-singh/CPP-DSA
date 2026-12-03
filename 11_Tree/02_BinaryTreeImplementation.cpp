/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      BINARY TREE  —  IMPLEMENTATION                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What will we build?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ The Node struct (used in EVERY tree file)
 *  ✔ 3 ways to build a tree: by hand, from a level-order array,
 *    and by inserting level by level
 *  ✔ Basic recursive functions: size, height, sum, max, search,
 *    count leaves, delete the whole tree
 *  ✔ A small BinaryTree class that puts it all together
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE NODE  +  THE build() HELPER                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        struct Node {
 *            int val;
 *            Node *left, *right;
 *            Node(int v) : val(v), left(nullptr), right(nullptr) {}
 *        };
 *
 *  ✔ build({1, 2, 3, -1, 4})   -1 = "no node here"
 *    reads the array LEVEL BY LEVEL (same as LeetCode input):
 *
 *        index:  0   1   2   3   4
 *        array: [1,  2,  3, -1,  4]
 *
 *                 1             1's children → 2, 3
 *               /   \           2's children → (none), 4
 *              2     3
 *               \
 *                4
 *
 *  ✔ We copy this build() helper into most question files, so any
 *    tree can be made in one line.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE RECURSION RECIPE  (works for 80% of tree questions)             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int solve(Node* root) {
 *            if (!root) return BASE;            // 1. empty tree
 *            int L = solve(root->left);         // 2. ask left child
 *            int R = solve(root->right);        // 3. ask right child
 *            return COMBINE(root->val, L, R);   // 4. combine
 *        }
 *
 *   QUESTION          BASE    COMBINE
 *   ────────────────  ──────  ─────────────────────────────
 *   size (count)      0       1 + L + R
 *   sum               0       val + L + R
 *   height (edges)    -1      1 + max(L, R)
 *   max value         -inf    max(val, L, R)
 *   leaves            0       (leaf ? 1 : L + R)
 *
 *  ✔ Time O(N) (each node visited once), Space O(H) for the stack
 *    H = height → O(log N) balanced, O(N) skewed
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  ALL FUNCTIONS IN THIS FILE                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   BUILD
 *   ────────
 *   build(vector)          ─► tree from a level-order array, -1 = null
 *   insertLevel(root, x)   ─► add x at the first free spot (BFS)
 *
 *   QUERIES
 *   ────────
 *   size(root)             ─► number of nodes
 *   height(root)           ─► longest root→leaf path in edges
 *   sum(root)              ─► sum of all values
 *   maxVal(root)           ─► biggest value
 *   search(root, x)        ─► is x in the tree?
 *   countLeaves(root)      ─► nodes with no children
 *
 *   CLEAN UP
 *   ────────
 *   destroy(root)          ─► delete every node (postorder)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Build by hand ->  new Node(x), then link left / right
│  ✔ Good for tiny trees and for understanding pointers
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

int main() {

    /*
              10
             /  \
            5    20
           /
          3
    */
    Node* root = new Node(10);
    root->left = new Node(5);
    root->right = new Node(20);
    root->left->left = new Node(3);

    cout << root->val << " " << root->left->val << " "
         << root->right->val << " " << root->left->left->val << endl;
    // 10 5 20 3
    cout << (root->right->left == nullptr) << endl;     // 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  build() ->  Node* build(const vector<int>& a);   // -1 = no node
│  ✔ Reads the array level by level using a queue
│  ✔ Same format as LeetCode: [1,2,3,null,4] → {1, 2, 3, -1, 4}
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* build(const vector<int>& a) {
    if (a.empty() || a[0] == -1) return nullptr;
    Node* root = new Node(a[0]);
    queue<Node*> q;
    q.push(root);
    int i = 1, n = a.size();
    while (!q.empty() && i < n) {
        Node* cur = q.front();
        q.pop();
        if (i < n && a[i] != -1) {
            cur->left = new Node(a[i]);
            q.push(cur->left);
        }
        i++;
        if (i < n && a[i] != -1) {
            cur->right = new Node(a[i]);
            q.push(cur->right);
        }
        i++;
    }
    return root;
}

int main() {

    Node* root = build({1, 2, 3, -1, 4});
    cout << root->val << endl;                  // 1
    cout << root->left->val << endl;            // 2
    cout << root->right->val << endl;           // 3
    cout << root->left->right->val << endl;     // 4
    cout << (root->left->left == nullptr) << endl;  // 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insertLevel() ->  void insertLevel(Node*& root, int x);
│  ✔ Puts x at the FIRST empty spot, scanning level by level (BFS)
│  ✔ Keeps the tree complete (like a heap shape)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

void insertLevel(Node*& root, int x) {
    if (!root) { root = new Node(x); return; }
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* cur = q.front();
        q.pop();
        if (!cur->left) { cur->left = new Node(x); return; }
        q.push(cur->left);
        if (!cur->right) { cur->right = new Node(x); return; }
        q.push(cur->right);
    }
}

void levelPrint(Node* root) {
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* c = q.front();
        q.pop();
        cout << c->val << " ";
        if (c->left) q.push(c->left);
        if (c->right) q.push(c->right);
    }
    cout << endl;
}

int main() {

    Node* root = nullptr;
    for (int x : {1, 2, 3, 4, 5, 6}) insertLevel(root, x);
    levelPrint(root);                           // 1 2 3 4 5 6
    cout << root->right->left->val << endl;     // 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  size / height / sum / maxVal ->  the recursion recipe
│  ✔ Each one: base case for nullptr, ask children, combine
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* build(const vector<int>& a) {
    if (a.empty() || a[0] == -1) return nullptr;
    Node* root = new Node(a[0]);
    queue<Node*> q;
    q.push(root);
    int i = 1, n = a.size();
    while (!q.empty() && i < n) {
        Node* cur = q.front(); q.pop();
        if (i < n && a[i] != -1) q.push(cur->left = new Node(a[i]));
        i++;
        if (i < n && a[i] != -1) q.push(cur->right = new Node(a[i]));
        i++;
    }
    return root;
}

int size(Node* r) { return r ? 1 + size(r->left) + size(r->right) : 0; }

int height(Node* r) {
    return r ? 1 + max(height(r->left), height(r->right)) : -1;
}

int sum(Node* r) { return r ? r->val + sum(r->left) + sum(r->right) : 0; }

int maxVal(Node* r) {
    if (!r) return INT_MIN;
    return max({r->val, maxVal(r->left), maxVal(r->right)});
}

int main() {

    /*
                1
              /   \
             2     3
            / \     \
           4   5     9
    */
    Node* root = build({1, 2, 3, 4, 5, -1, 9});

    cout << "size   = " << size(root) << endl;      // size   = 6
    cout << "height = " << height(root) << endl;    // height = 2
    cout << "sum    = " << sum(root) << endl;       // sum    = 24
    cout << "max    = " << maxVal(root) << endl;    // max    = 9

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  search / countLeaves ->  return early when found
│  ✔ search: found here OR in left OR in right
│  ✔ Time O(N): a plain binary tree has no order, so we may check all
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* build(const vector<int>& a) {
    if (a.empty() || a[0] == -1) return nullptr;
    Node* root = new Node(a[0]);
    queue<Node*> q;
    q.push(root);
    int i = 1, n = a.size();
    while (!q.empty() && i < n) {
        Node* cur = q.front(); q.pop();
        if (i < n && a[i] != -1) q.push(cur->left = new Node(a[i]));
        i++;
        if (i < n && a[i] != -1) q.push(cur->right = new Node(a[i]));
        i++;
    }
    return root;
}

bool search(Node* r, int x) {
    if (!r) return false;
    return r->val == x || search(r->left, x) || search(r->right, x);
}

int countLeaves(Node* r) {
    if (!r) return 0;
    if (!r->left && !r->right) return 1;
    return countLeaves(r->left) + countLeaves(r->right);
}

int main() {

    Node* root = build({1, 2, 3, 4, 5, -1, 9});

    cout << boolalpha;
    cout << search(root, 5) << " " << search(root, 7) << endl;  // true false
    cout << countLeaves(root) << endl;                          // 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  destroy() ->  delete children FIRST, then the node (postorder)
│  ✔ If you delete the parent first, you lose the child pointers
│  ✔ Prints the order of deletion
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

void destroy(Node*& r) {
    if (!r) return;
    destroy(r->left);
    destroy(r->right);
    cout << "delete " << r->val << endl;
    delete r;
    r = nullptr;
}

int main() {

    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);

    destroy(root);
    // delete 4
    // delete 2
    // delete 3
    // delete 1
    cout << (root == nullptr) << endl;      // 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  BinaryTree class ->  build, size, height, print, auto delete
│  ✔ The destructor frees memory (RAII), no leaks
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

class BinaryTree {
    struct Node {
        int val;
        Node *left, *right;
        Node(int v) : val(v), left(nullptr), right(nullptr) {}
    };
    Node* root = nullptr;

    int size(Node* r) const {
        return r ? 1 + size(r->left) + size(r->right) : 0;
    }
    int height(Node* r) const {
        return r ? 1 + max(height(r->left), height(r->right)) : -1;
    }
    void destroy(Node* r) {
        if (!r) return;
        destroy(r->left);
        destroy(r->right);
        delete r;
    }

public:
    BinaryTree(const vector<int>& a) {
        if (a.empty() || a[0] == -1) return;
        root = new Node(a[0]);
        queue<Node*> q;
        q.push(root);
        int i = 1, n = a.size();
        while (!q.empty() && i < n) {
            Node* c = q.front(); q.pop();
            if (i < n && a[i] != -1) q.push(c->left = new Node(a[i]));
            i++;
            if (i < n && a[i] != -1) q.push(c->right = new Node(a[i]));
            i++;
        }
    }
    ~BinaryTree() { destroy(root); }

    int size() const { return size(root); }
    int height() const { return height(root); }

    void printLevels() const {
        if (!root) return;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            int cnt = q.size();
            while (cnt--) {
                Node* c = q.front(); q.pop();
                cout << c->val << " ";
                if (c->left) q.push(c->left);
                if (c->right) q.push(c->right);
            }
            cout << endl;
        }
    }
};

int main() {

    BinaryTree t({1, 2, 3, 4, 5, -1, 9});
    cout << t.size() << " " << t.height() << endl;  // 6 2
    t.printLevels();
    // 1
    // 2 3
    // 4 5 9

    return 0;
}
