/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      35.  RECOVER BINARY SEARCH TREE                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Inorder, find the 2 swaps   Source : LeetCode 99
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Exactly TWO nodes of a BST were swapped by mistake. Fix the tree
 *    without changing its shape (swap the two values back).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *              3                            2
 *            /   \                        /   \
 *           1     4        ──►           1     4
 *                /                            /
 *               2                            3
 *
 *        inorder before:  1  3  2  4       (3 and 2 are out of order)
 *        inorder after :  1  2  3  4
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "BST" + "two nodes swapped" / "fix the BST"
 *  ✔ Reason  : inorder of a correct BST is sorted. A swap of two
 *    values creates "drops" (prev > cur) in the inorder sequence:
 *        far apart swap  → 2 drops: first = prev of 1st drop,
 *                                   second = cur of 2nd drop
 *        neighbours swap → 1 drop:  first = prev, second = cur
 *    Track prev during inorder, record first and second, swap them.
 *  ✔ Pattern : inorder with prev pointer (like file 29)
 *
 *        inorder:   1   [6]   3   4   5   [2]   7
 *                         ▼ drop 1           ▼ drop 2
 *                        6 > 3              5 > 2
 *                     first = 6          second = 2   → swap 6 and 2
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. inorder, sort values, rewrite O(N log N)    O(N)
 *   2. inorder + prev, find 2 nodes  O(N)          O(H)
 *   3. same with Morris traversal    O(N)          O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort and rewrite ->  collect values, sort, write back in inorder
│  ✔ Easy, but O(N log N) and O(N) memory
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

void collect(Node* r, vector<int>& v) {
    if (!r) return;
    collect(r->left, v); v.push_back(r->val); collect(r->right, v);
}

void rewrite(Node* r, const vector<int>& v, int& i) {
    if (!r) return;
    rewrite(r->left, v, i);
    r->val = v[i++];
    rewrite(r->right, v, i);
}

void print(Node* r) {
    if (!r) return;
    print(r->left); cout << r->val << " "; print(r->right);
}

int main() {

    Node* root = new Node(3);
    root->left = new Node(1);
    root->right = new Node(4);
    root->right->left = new Node(2);

    vector<int> v;
    collect(root, v);
    sort(v.begin(), v.end());
    int i = 0;
    rewrite(root, v, i);
    print(root); cout << endl;              // 1 2 3 4
    cout << "root = " << root->val << endl; // root = 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Inorder + prev (BEST) ->  find first and second wrong nodes, swap
│  ✔ Time O(N), Space O(H)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node *first = nullptr, *second = nullptr, *prevNode = nullptr;

void inorder(Node* r) {
    if (!r) return;
    inorder(r->left);
    if (prevNode && prevNode->val > r->val) {   // a drop
        if (!first) first = prevNode;
        second = r;
    }
    prevNode = r;
    inorder(r->right);
}

void print(Node* r) {
    if (!r) return;
    print(r->left); cout << r->val << " "; print(r->right);
}

int main() {

    //            4                 correct BST was 1..7
    //          /   \               6 and 2 were swapped
    //         6     2  ◄─┐
    //        / \   / \   │
    //       1   3 5   7  └ wrong
    Node* root = new Node(4);
    root->left = new Node(6);
    root->right = new Node(2);
    root->left->left = new Node(1);
    root->left->right = new Node(3);
    root->right->left = new Node(5);
    root->right->right = new Node(7);

    print(root); cout << endl;              // 1 6 3 4 5 2 7
    inorder(root);
    swap(first->val, second->val);
    print(root); cout << endl;              // 1 2 3 4 5 6 7

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Morris inorder ->  same drop check, O(1) extra space
│  ✔ Uses the threaded traversal from 03_Traversals.cpp
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

void recover(Node* root) {
    Node *first = nullptr, *second = nullptr, *prev = nullptr;
    auto visit = [&](Node* c) {
        if (prev && prev->val > c->val) {
            if (!first) first = prev;
            second = c;
        }
        prev = c;
    };
    Node* cur = root;
    while (cur) {
        if (!cur->left) { visit(cur); cur = cur->right; continue; }
        Node* p = cur->left;
        while (p->right && p->right != cur) p = p->right;
        if (!p->right) { p->right = cur; cur = cur->left; }
        else { p->right = nullptr; visit(cur); cur = cur->right; }
    }
    swap(first->val, second->val);
}

void print(Node* r) {
    if (!r) return;
    print(r->left); cout << r->val << " "; print(r->right);
}

int main() {

    Node* root = new Node(3);
    root->left = new Node(1);
    root->right = new Node(4);
    root->right->left = new Node(2);

    recover(root);
    print(root); cout << endl;              // 1 2 3 4

    return 0;
}
