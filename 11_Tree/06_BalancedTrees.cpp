/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   BALANCED TREES  —  AVL  +  RED-BLACK                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why do we need balance?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ BST speed = O(height). Insert sorted data into a plain BST:
 *
 *        insert 1, 2, 3, 4, 5             what we WANT
 *
 *        1                                       2
 *         \                                    /   \
 *          2                                  1     4
 *           \           height 4                   / \     height 2
 *            3          search = O(N)             3   5    O(log N)
 *             \
 *              4
 *               \
 *                5
 *
 *  ✔ A balanced tree FIXES its shape after each insert / delete using
 *    ROTATIONS, so height stays O(log N).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  AVL TREE  —  the rule                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Balance factor (BF) of a node = height(left) - height(right)
 *  ✔ AVL rule: BF must be -1, 0 or +1 for EVERY node
 *  ✔ After insert, walk up. The first node with BF = +2 or -2 is
 *    fixed with a rotation.
 *
 *            30  BF = 2 ✘                 20   BF = 0 ✔
 *           /                            /  \
 *          20  BF = 1      ──►         10    30
 *         /
 *        10
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  RIGHT ROTATION  (fixes Left-Left case)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *               y                          x
 *              / \                       /   \
 *             x   T3     rotate right   T1    y
 *            / \        ────────────►        / \
 *           T1  T2                          T2  T3
 *
 *        steps:  x = y->left
 *                y->left  = x->right   (T2 moves across)
 *                x->right = y
 *                x is the new root of this subtree
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  LEFT ROTATION  (fixes Right-Right case)                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *             x                              y
 *            / \                           /   \
 *           T1  y        rotate left      x     T3
 *              / \      ────────────►    / \
 *             T2  T3                    T1  T2
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  THE 4 CASES                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CASE   SHAPE (node z is unbalanced)       FIX
 *   ─────  ─────────────────────────────────  ─────────────────────────
 *   LL     new key in left of left child      rotate RIGHT at z
 *   RR     new key in right of right child    rotate LEFT at z
 *   LR     new key in right of left child     rotate LEFT at z->left,
 *                                             then RIGHT at z
 *   RL     new key in left of right child     rotate RIGHT at z->right,
 *                                             then LEFT at z
 *
 *        LR example:  insert 30, 10, 20
 *
 *          30              30               20
 *         /               /                /  \
 *        10     ──►     20      ──►      10    30
 *          \           /
 *           20       10
 *       left-rotate 10    right-rotate 30
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  RED-BLACK TREE  (used by std::set / std::map)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Rules:
 *        1) every node is RED or BLACK
 *        2) root is BLACK
 *        3) a RED node can't have a RED child (no two reds in a row)
 *        4) every path from a node down to null has the SAME number
 *           of BLACK nodes
 *  ✔ Result: longest path <= 2 × shortest path → height <= 2 log N
 *  ✔ Fixes with recolouring + rotations (fewer rotations than AVL)
 *
 *   TREE         BALANCE        SEARCH     INSERT/DELETE   USED IN
 *   ───────────  ─────────────  ─────────  ──────────────  ──────────
 *   AVL          strict (±1)    faster     more rotations  databases,
 *                                                          lookups
 *   Red-black    loose (2x)     a bit      fewer rotations std::set,
 *                               slower                     std::map,
 *                                                          Java TreeMap
 *
 *  ✔ In interviews: know the IDEA of rotations + AVL insert code.
 *    In real code: just use std::set / std::map.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Rotations ->  rotateRight(y), rotateLeft(x)
│  ✔ Only 2-3 pointers change. Inorder (sorted) order stays the same.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    return y;
}

void inorder(Node* r) {
    if (!r) return;
    inorder(r->left); cout << r->val << " "; inorder(r->right);
}

int main() {

    // left-left chain: 30 → 20 → 10
    Node* root = new Node(30);
    root->left = new Node(20);
    root->left->left = new Node(10);

    root = rotateRight(root);
    cout << root->val << " " << root->left->val << " "
         << root->right->val << endl;       // 20 10 30
    inorder(root); cout << endl;            // 10 20 30

    root = rotateLeft(root);                // back to a right lean
    cout << root->val << endl;              // 30
    inorder(root); cout << endl;            // 10 20 30

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  AVL insert ->  normal BST insert + update height + fix 4 cases
│  ✔ Inserting 1..7 in sorted order still gives height 2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int val, h;                             // h = height (leaf = 1)
    Node *left, *right;
    Node(int v) : val(v), h(1), left(nullptr), right(nullptr) {}
};

int ht(Node* n) { return n ? n->h : 0; }
int bf(Node* n) { return n ? ht(n->left) - ht(n->right) : 0; }
void upd(Node* n) { n->h = 1 + max(ht(n->left), ht(n->right)); }

Node* rotR(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    upd(y); upd(x);
    return x;
}

Node* rotL(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    upd(x); upd(y);
    return y;
}

Node* insert(Node* r, int x) {
    if (!r) return new Node(x);
    if (x < r->val) r->left = insert(r->left, x);
    else if (x > r->val) r->right = insert(r->right, x);
    else return r;

    upd(r);
    int b = bf(r);
    if (b > 1 && x < r->left->val) return rotR(r);          // LL
    if (b < -1 && x > r->right->val) return rotL(r);        // RR
    if (b > 1 && x > r->left->val) {                        // LR
        r->left = rotL(r->left);
        return rotR(r);
    }
    if (b < -1 && x < r->right->val) {                      // RL
        r->right = rotR(r->right);
        return rotL(r);
    }
    return r;
}

void preorder(Node* r) {
    if (!r) return;
    cout << r->val << " "; preorder(r->left); preorder(r->right);
}

int main() {

    Node* root = nullptr;
    for (int x = 1; x <= 7; x++) root = insert(root, x);

    cout << "root   = " << root->val << endl;       // root   = 4
    cout << "height = " << root->h - 1 << endl;     // height = 2
    preorder(root); cout << endl;                   // 4 2 1 3 6 5 7

    /*
                  4
                /   \
               2     6
              / \   / \
             1   3 5   7
    */

    Node* lr = nullptr;
    for (int x : {30, 10, 20}) lr = insert(lr, x);  // LR case
    preorder(lr); cout << endl;                     // 20 10 30

    return 0;
}
