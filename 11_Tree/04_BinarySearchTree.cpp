/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         BINARY SEARCH TREE (BST)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a BST?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A binary tree where, for EVERY node:
 *        all values in the LEFT subtree   <  node->val
 *        all values in the RIGHT subtree  >  node->val
 *  ✔ So at each node we know which side to go → like binary search
 *  ✔ Inorder traversal of a BST = SORTED order
 *
 *                 50
 *               /    \
 *             30      70
 *            /  \    /  \
 *          20   40  60   80          inorder: 20 30 40 50 60 70 80
 *
 *  ⚠ Checking only parent vs child is NOT enough. Every value in the
 *    whole left subtree must be smaller (see 29_ValidateBST.cpp).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL OPERATIONS                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   OPERATION         HOW                                  TIME
 *   ────────────────  ───────────────────────────────────  ────────
 *   search(x)         go left if x < val, right if bigger  O(H)
 *   insert(x)         search, attach at the empty spot     O(H)
 *   delete(x)         3 cases (see below)                  O(H)
 *   min / max         leftmost / rightmost node            O(H)
 *   floor(x)          biggest value <= x                   O(H)
 *   ceil(x)           smallest value >= x                  O(H)
 *   sorted print      inorder                              O(N)
 *
 *  ✔ H = height → O(log N) if balanced, O(N) if skewed
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SEARCH  /  INSERT  picture                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *     insert 65:   65 > 50 → right     65 < 70 → left
 *                  65 > 60 → right     empty → put 65 here
 *
 *                 50
 *               /    \
 *             30      70
 *            /  \    /  \
 *          20   40  60   80
 *                     \
 *                      65   ◄── new
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  SEARCH path picture  (search 40, then search 45)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *          search 40                         search 45
 *
 *            [50]  40 < 50 go left             [50]  45 < 50 left
 *            /                                 /
 *         [30]     40 > 30 go right         [30]     45 > 30 right
 *            \                                 \
 *            [40]  FOUND ✔                     [40]  45 > 40 right
 *                                                 \
 *                                                 null → NOT FOUND
 *
 *  ✔ Only ONE path from root to leaf is checked → O(height)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  DELETE  —  3 cases                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CASE 1: leaf            → just remove it
 *   CASE 2: one child       → replace node with its child
 *   CASE 3: two children    → copy the INORDER SUCCESSOR (smallest
 *                             in right subtree) into the node, then
 *                             delete that successor from the right
 *
 *     CASE 1: delete 20 (leaf)          CASE 2: delete 30 (one child)
 *
 *            50            50                 50              50
 *           /      ──►    /                  /       ──►     /
 *         30            30                 30              40
 *        /  \             \                  \
 *      20    40            40                 40
 *      ▲ gone                              40 moves up into 30's place
 *
 *     CASE 3: delete 50 (two children):  successor = 60 (leftmost of right)
 *
 *                 50                         60
 *               /    \                     /    \
 *             30      70       ──►       30      70
 *            /  \    /  \               /  \       \
 *          20   40  60   80           20   40       80
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  FLOOR / CEIL walk  (x = 65)                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *            [50]   50 < 65 → floor candidate = 50, go right
 *               \
 *               [70]   70 > 65 → ceil candidate = 70, go left
 *               /
 *            [60]   60 < 65 → floor candidate = 60, go right
 *               \
 *               null → stop.   floor = 60,  ceil = 70
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  BST vs STL set                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ A plain BST can become skewed (insert sorted data) → O(N)
 *  ✔ std::set / std::map are SELF-BALANCING BSTs (red-black tree)
 *    → always O(log N). In real code use set / map (file 05).
 *  ✔ Write your own BST to learn and for interview questions.
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert() / search() ->  Node* insert(Node* root, int x);
│                          bool search(Node* root, int x);
│  ✔ Go left or right by comparing, like binary search
│  ✔ Duplicates: here we ignore them (common choice)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int x) {
    if (!root) return new Node(x);
    if (x < root->val) root->left = insert(root->left, x);
    else if (x > root->val) root->right = insert(root->right, x);
    return root;                            // x == val → ignore
}

bool search(Node* root, int x) {
    while (root) {                          // iterative: O(1) space
        if (x == root->val) return true;
        root = (x < root->val) ? root->left : root->right;
    }
    return false;
}

void inorder(Node* r) {
    if (!r) return;
    inorder(r->left);
    cout << r->val << " ";
    inorder(r->right);
}

int main() {

    Node* root = nullptr;
    for (int x : {50, 30, 70, 20, 40, 60, 80, 65})
        root = insert(root, x);

    inorder(root);                          // 20 30 40 50 60 65 70 80
    cout << endl;
    cout << boolalpha << search(root, 65) << " "
         << search(root, 45) << endl;       // true false

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  findMin() / findMax() ->  go fully left / fully right
│  ✔ Smallest value is the LEFTMOST node, biggest is the RIGHTMOST
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int x) {
    if (!root) return new Node(x);
    if (x < root->val) root->left = insert(root->left, x);
    else if (x > root->val) root->right = insert(root->right, x);
    return root;
}

int findMin(Node* r) { while (r->left) r = r->left; return r->val; }
int findMax(Node* r) { while (r->right) r = r->right; return r->val; }

int main() {

    Node* root = nullptr;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) root = insert(root, x);
    cout << findMin(root) << " " << findMax(root) << endl;     // 20 80

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  deleteNode() ->  Node* deleteNode(Node* root, int x);
│  ✔ Case 1 leaf, Case 2 one child, Case 3 two children (successor)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int x) {
    if (!root) return new Node(x);
    if (x < root->val) root->left = insert(root->left, x);
    else if (x > root->val) root->right = insert(root->right, x);
    return root;
}

Node* deleteNode(Node* root, int x) {
    if (!root) return nullptr;
    if (x < root->val) root->left = deleteNode(root->left, x);
    else if (x > root->val) root->right = deleteNode(root->right, x);
    else {
        if (!root->left) {                  // case 1 + 2
            Node* r = root->right;
            delete root;
            return r;
        }
        if (!root->right) {                 // case 2
            Node* l = root->left;
            delete root;
            return l;
        }
        Node* succ = root->right;           // case 3
        while (succ->left) succ = succ->left;
        root->val = succ->val;
        root->right = deleteNode(root->right, succ->val);
    }
    return root;
}

void inorder(Node* r) {
    if (!r) return;
    inorder(r->left);
    cout << r->val << " ";
    inorder(r->right);
}

int main() {

    Node* root = nullptr;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) root = insert(root, x);

    root = deleteNode(root, 20);            // leaf
    inorder(root); cout << endl;            // 30 40 50 60 70 80
    root = deleteNode(root, 30);            // one child
    inorder(root); cout << endl;            // 40 50 60 70 80
    root = deleteNode(root, 50);            // two children (root)
    inorder(root); cout << endl;            // 40 60 70 80
    cout << "new root = " << root->val << endl;     // new root = 60

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  floor() / ceil() ->  biggest <= x  /  smallest >= x
│  ✔ Walk down: remember the best candidate seen so far
│  ✔ Real-world: "cheapest flight that is at least 500 rupees"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int x) {
    if (!root) return new Node(x);
    if (x < root->val) root->left = insert(root->left, x);
    else if (x > root->val) root->right = insert(root->right, x);
    return root;
}

int floorBST(Node* r, int x) {
    int ans = -1;
    while (r) {
        if (r->val == x) return x;
        if (r->val < x) { ans = r->val; r = r->right; }  // candidate
        else r = r->left;
    }
    return ans;
}

int ceilBST(Node* r, int x) {
    int ans = -1;
    while (r) {
        if (r->val == x) return x;
        if (r->val > x) { ans = r->val; r = r->left; }   // candidate
        else r = r->right;
    }
    return ans;
}

int main() {

    Node* root = nullptr;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) root = insert(root, x);

    cout << floorBST(root, 65) << " " << ceilBST(root, 65) << endl;  // 60 70
    cout << floorBST(root, 10) << " " << ceilBST(root, 90) << endl;  // -1 -1
    cout << floorBST(root, 40) << endl;                              // 40

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  BST class ->  insert, contains, erase, sorted list, auto delete
│  ✔ Puts everything above into one reusable class
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class BST {
    struct Node {
        int val;
        Node *left = nullptr, *right = nullptr;
        Node(int v) : val(v) {}
    };
    Node* root = nullptr;
    int count = 0;

    Node* ins(Node* r, int x) {
        if (!r) { count++; return new Node(x); }
        if (x < r->val) r->left = ins(r->left, x);
        else if (x > r->val) r->right = ins(r->right, x);
        return r;
    }
    Node* del(Node* r, int x) {
        if (!r) return nullptr;
        if (x < r->val) r->left = del(r->left, x);
        else if (x > r->val) r->right = del(r->right, x);
        else if (!r->left || !r->right) {
            Node* child = r->left ? r->left : r->right;
            delete r;
            count--;
            return child;
        } else {
            Node* s = r->right;
            while (s->left) s = s->left;
            r->val = s->val;
            r->right = del(r->right, s->val);
        }
        return r;
    }
    void collect(Node* r, vector<int>& out) const {
        if (!r) return;
        collect(r->left, out);
        out.push_back(r->val);
        collect(r->right, out);
    }
    void destroy(Node* r) {
        if (!r) return;
        destroy(r->left); destroy(r->right);
        delete r;
    }

public:
    ~BST() { destroy(root); }
    void insert(int x) { root = ins(root, x); }
    void erase(int x) { root = del(root, x); }
    bool contains(int x) const {
        Node* r = root;
        while (r && r->val != x) r = x < r->val ? r->left : r->right;
        return r != nullptr;
    }
    int size() const { return count; }
    vector<int> sorted() const {
        vector<int> out;
        collect(root, out);
        return out;
    }
};

int main() {

    BST roll;                               // roll numbers
    for (int x : {42, 17, 88, 5, 23, 17}) roll.insert(x);

    for (int x : roll.sorted()) cout << x << " ";   // 5 17 23 42 88
    cout << endl;
    cout << roll.size() << endl;                    // 5
    roll.erase(42);
    cout << boolalpha << roll.contains(42) << " " << roll.size() << endl;
    // false 4

    return 0;
}
