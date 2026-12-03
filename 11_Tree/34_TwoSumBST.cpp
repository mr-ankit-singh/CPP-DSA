/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           34.  TWO SUM IN A BST                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BST iterators (two pointer) Source : LeetCode 653
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return true if there are TWO different nodes whose values add up
 *    to k
 *
 *  Example   (k = 9)
 *  ────────────────────────────────────────────────────────────────────────────
 *                 5
 *               /   \
 *              3     6           inorder: 2 3 4 5 6 7
 *             / \     \                   ▲         ▲
 *            2   4     7                  l         r
 *
 *        2 + 7 = 9 ✔  → Output : true
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "two sum" + "BST"
 *  ✔ Reason  : inorder of a BST is a SORTED list. Two sum on a sorted
 *    list = TWO POINTERS (smallest + largest, move inward).
 *    To avoid storing the whole list, use two STACK iterators:
 *        left iterator  → next smallest  (normal inorder)
 *        right iterator → next largest   (reverse inorder)
 *  ✔ Pattern : BST + two pointers via iterators
 *
 *        two pointer steps (k = 9):
 *
 *        l=2, r=7 → 9 = k → FOUND ✔
 *        (if sum < k → move l forward, if sum > k → move r back)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. DFS + hash set                O(N)      O(N)
 *   2. inorder vector + 2 pointers   O(N)      O(N)
 *   3. two BST iterators  (best)     O(N)      O(H)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS + hash set ->  at each node check if (k - val) was seen
│  ✔ Works on ANY binary tree
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* r, int x) {
    if (!r) return new Node(x);
    if (x < r->val) r->left = insert(r->left, x);
    else r->right = insert(r->right, x);
    return r;
}

bool find(Node* r, int k, unordered_set<int>& seen) {
    if (!r) return false;
    if (seen.count(k - r->val)) return true;
    seen.insert(r->val);
    return find(r->left, k, seen) || find(r->right, k, seen);
}

int main() {

    Node* root = nullptr;
    for (int x : {5, 3, 6, 2, 4, 7}) root = insert(root, x);
    unordered_set<int> s1, s2;
    cout << boolalpha << find(root, 9, s1) << " "
         << find(root, 28, s2) << endl;     // true false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Inorder + two pointers ->  sorted vector, l from left, r from right
│  ✔ Uses the BST order, O(N) memory
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* r, int x) {
    if (!r) return new Node(x);
    if (x < r->val) r->left = insert(r->left, x);
    else r->right = insert(r->right, x);
    return r;
}

void inorder(Node* r, vector<int>& v) {
    if (!r) return;
    inorder(r->left, v); v.push_back(r->val); inorder(r->right, v);
}

bool twoSum(Node* root, int k) {
    vector<int> v;
    inorder(root, v);
    int l = 0, r = v.size() - 1;
    while (l < r) {
        int s = v[l] + v[r];
        if (s == k) return true;
        if (s < k) l++; else r--;
    }
    return false;
}

int main() {

    Node* root = nullptr;
    for (int x : {5, 3, 6, 2, 4, 7}) root = insert(root, x);
    cout << boolalpha << twoSum(root, 9) << " " << twoSum(root, 28) << endl;
    // true false

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two BST iterators (BEST) ->  next() smallest, prev() largest
│  ✔ Each iterator is an iterative inorder with a stack → O(H) memory
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* r, int x) {
    if (!r) return new Node(x);
    if (x < r->val) r->left = insert(r->left, x);
    else r->right = insert(r->right, x);
    return r;
}

class BSTIterator {
    stack<Node*> st;
    bool reverse;                           // true → biggest first
    void pushAll(Node* n) {
        while (n) { st.push(n); n = reverse ? n->right : n->left; }
    }
public:
    BSTIterator(Node* root, bool rev) : reverse(rev) { pushAll(root); }
    int next() {
        Node* n = st.top(); st.pop();
        pushAll(reverse ? n->left : n->right);
        return n->val;
    }
};

bool twoSum(Node* root, int k) {
    BSTIterator lo(root, false), hi(root, true);
    int l = lo.next(), r = hi.next();
    while (l < r) {
        int s = l + r;
        if (s == k) return true;
        if (s < k) l = lo.next(); else r = hi.next();
    }
    return false;
}

int main() {

    Node* root = nullptr;
    for (int x : {5, 3, 6, 2, 4, 7}) root = insert(root, x);
    cout << boolalpha << twoSum(root, 9) << " " << twoSum(root, 28) << " "
         << twoSum(root, 13) << endl;       // true false true

    return 0;
}
