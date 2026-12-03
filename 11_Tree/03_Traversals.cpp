/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              TREE TRAVERSALS                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a traversal?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Visiting EVERY node exactly once in some order
 *  ✔ Two families:
 *        DFS (depth first)   → go deep first   → recursion / stack
 *        BFS (breadth first) → level by level  → queue
 *
 *  The 3 DFS orders  (the name tells WHEN the root is visited)
 *  ────────────────────────────────────────────────────────────────────────────
 *        PREorder   :  Root  Left  Right     (root BEFORE children)
 *        INorder    :  Left  Root  Right     (root IN the middle)
 *        POSTorder  :  Left  Right Root      (root AFTER children)
 *
 *                    1
 *                  /   \
 *                 2     3
 *                / \     \
 *               4   5     6
 *
 *        preorder   : 1 2 4 5 3 6
 *        inorder    : 4 2 5 1 3 6
 *        postorder  : 4 5 2 6 3 1
 *        level order: 1 2 3 4 5 6
 *
 *  Easy trick to get them by hand
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Walk around the tree from the left side, keeping it on your left.
 *    Each node is passed 3 times:
 *        print on the 1st pass (its LEFT side)    → preorder
 *        print on the 2nd pass (its BOTTOM)       → inorder
 *        print on the 3rd pass (its RIGHT side)   → postorder
 *        Euler walk picture (numbers = when each order prints):
 *
 *                 pre ┐   ┌ post
 *                    ( 1 )
 *                   /  in \
 *                  /       \
 *          pre ┐  /         \  ┌ post
 *             ( 2 )         ( 3 )
 *             / in\            in\
 *            /     \              \
 *         ( 4 )   ( 5 )          ( 6 )
 *
 *        the walk goes:  1 → 2 → 4 → 2 → 5 → 2 → 1 → 3 → 6 → 3 → 1
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  RECURSION CALL STACK  —  inorder step by step                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   call stack (top on right)       action           printed so far
 *   ──────────────────────────────  ───────────────  ──────────────
 *   in(1)                           go left
 *   in(1) in(2)                     go left
 *   in(1) in(2) in(4)               left = null
 *   in(1) in(2) in(4)               print 4          4
 *   in(1) in(2)                     print 2          4 2
 *   in(1) in(2) in(5)               print 5          4 2 5
 *   in(1)                           print 1          4 2 5 1
 *   in(1) in(3)                     left null, 3     4 2 5 1 3
 *   in(1) in(3) in(6)               print 6          4 2 5 1 3 6
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  LEVEL ORDER  —  queue step by step                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   queue (front on left)    pop    print      push children
 *   ─────────────────────    ───    ─────      ─────────────
 *   [1]                      1      1          2, 3
 *   [2, 3]                   2      2          4, 5
 *   [3, 4, 5]                3      3          6
 *   [4, 5, 6]                4      4          -
 *   [5, 6]                   5      5          -
 *   [6]                      6      6          -
 *   []                       done → 1 2 3 4 5 6
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  ITERATIVE PREORDER  —  stack step by step                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   stack (top on right)     pop    print      push RIGHT, then LEFT
 *   ─────────────────────    ───    ─────      ─────────────────────
 *   [1]                      1      1          3, 2
 *   [3, 2]                   2      2          5, 4
 *   [3, 5, 4]                4      4          -
 *   [3, 5]                   5      5          -
 *   [3]                      3      3          6
 *   [6]                      6      6          -
 *   → 1 2 4 5 3 6
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHICH TRAVERSAL WHEN?                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ORDER        USE IT WHEN                       EXAMPLE QUESTION
 *   ───────────  ────────────────────────────────  ──────────────────
 *   preorder     parent info must go DOWN first    path sum, copy tree,
 *                (top-down)                        serialize
 *   inorder      BST → gives SORTED order          kth smallest, valid
 *                                                  BST
 *   postorder    need children's answer FIRST      height, diameter,
 *                (bottom-up)                       delete tree
 *   level order  anything "per level"              right view, width,
 *                                                  min depth
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  COMPLEXITY                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   METHOD                 TIME    EXTRA SPACE
 *   ─────────────────────  ──────  ────────────────────────────
 *   recursive DFS          O(N)    O(H) call stack
 *   iterative DFS (stack)  O(N)    O(H) stack
 *   level order (queue)    O(N)    O(W) W = max width (~N/2)
 *   Morris inorder         O(N)    O(1)  (changes links, restores)
 *
 *  ⚠ Skewed tree: H = N → deep recursion can overflow the stack
 *    (around 10^5 levels). Use iterative versions then.
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Preorder (recursive) ->  visit(root); pre(left); pre(right);
│  ✔ Root first. Used to copy / serialize a tree.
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

void preorder(Node* r) {
    if (!r) return;
    cout << r->val << " ";
    preorder(r->left);
    preorder(r->right);
}

int main() {

    Node* root = build({1, 2, 3, 4, 5, -1, 6});
    preorder(root);                         // 1 2 4 5 3 6
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Inorder (recursive) ->  in(left); visit(root); in(right);
│  ✔ On a BST it prints the values in SORTED order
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

void inorder(Node* r) {
    if (!r) return;
    inorder(r->left);
    cout << r->val << " ";
    inorder(r->right);
}

int main() {

    inorder(build({1, 2, 3, 4, 5, -1, 6}));     // 4 2 5 1 3 6
    cout << endl;

    inorder(build({8, 3, 10, 1, 6, -1, 14}));   // 1 3 6 8 10 14  (BST)
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Postorder (recursive) ->  post(left); post(right); visit(root);
│  ✔ Children first. Used for height, delete tree, bottom-up answers.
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

void postorder(Node* r) {
    if (!r) return;
    postorder(r->left);
    postorder(r->right);
    cout << r->val << " ";
}

int main() {

    postorder(build({1, 2, 3, 4, 5, -1, 6}));   // 4 5 2 6 3 1
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Level order (BFS) ->  queue: pop a node, print it, push its children
│  ✔ To know where a level ends: process q.size() nodes at a time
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

int main() {

    Node* root = build({1, 2, 3, 4, 5, -1, 6});
    queue<Node*> q;
    q.push(root);
    int level = 0;
    while (!q.empty()) {
        int cnt = q.size();                 // nodes on this level
        cout << "level " << level++ << ": ";
        while (cnt--) {
            Node* c = q.front(); q.pop();
            cout << c->val << " ";
            if (c->left) q.push(c->left);
            if (c->right) q.push(c->right);
        }
        cout << endl;
    }
    // level 0: 1
    // level 1: 2 3
    // level 2: 4 5 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterative preorder ->  stack: pop, print, push RIGHT then LEFT
│  ✔ Right is pushed first so that left comes out first
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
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

int main() {

    Node* root = build({1, 2, 3, 4, 5, -1, 6});
    stack<Node*> st;
    st.push(root);
    while (!st.empty()) {
        Node* c = st.top(); st.pop();
        cout << c->val << " ";
        if (c->right) st.push(c->right);
        if (c->left) st.push(c->left);
    }
    cout << endl;                           // 1 2 4 5 3 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterative inorder ->  go LEFT as far as possible, pop, go right once
│  ✔ Very common in interviews (BST iterator, kth smallest)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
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

int main() {

    Node* cur = build({1, 2, 3, 4, 5, -1, 6});
    stack<Node*> st;
    while (cur || !st.empty()) {
        while (cur) {                       // go left fully
            st.push(cur);
            cur = cur->left;
        }
        cur = st.top(); st.pop();
        cout << cur->val << " ";
        cur = cur->right;                   // then right subtree
    }
    cout << endl;                           // 4 2 5 1 3 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterative postorder ->  do "Root Right Left" with a stack, reverse it
│  ✔ Reverse of (Root, Right, Left) = (Left, Right, Root) = postorder
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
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

int main() {

    Node* root = build({1, 2, 3, 4, 5, -1, 6});
    stack<Node*> st;
    vector<int> out;
    st.push(root);
    while (!st.empty()) {
        Node* c = st.top(); st.pop();
        out.push_back(c->val);              // root
        if (c->left) st.push(c->left);      // left pushed first,
        if (c->right) st.push(c->right);    // so right is popped first
    }
    reverse(out.begin(), out.end());
    for (int x : out) cout << x << " ";     // 4 5 2 6 3 1
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Morris inorder ->  O(1) extra space, no stack, no recursion
│  ✔ Make a temporary link from the rightmost node of the left
│    subtree back to the current node, then remove it later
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

int main() {

    Node* cur = build({1, 2, 3, 4, 5, -1, 6});
    while (cur) {
        if (!cur->left) {
            cout << cur->val << " ";
            cur = cur->right;
        } else {
            Node* pre = cur->left;          // rightmost in left subtree
            while (pre->right && pre->right != cur) pre = pre->right;
            if (!pre->right) {
                pre->right = cur;           // make the thread
                cur = cur->left;
            } else {
                pre->right = nullptr;       // remove the thread
                cout << cur->val << " ";
                cur = cur->right;
            }
        }
    }
    cout << endl;                           // 4 2 5 1 3 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  All 3 orders in one pass ->  stack of {node, state}
│  ✔ state 1 → pre, state 2 → in, state 3 → post
│  ✔ Shows that all DFS orders are the same walk, printed at a
│    different moment
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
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

int main() {

    Node* root = build({1, 2, 3, 4, 5, -1, 6});
    vector<int> pre, in, post;
    stack<pair<Node*, int>> st;
    st.push({root, 1});
    while (!st.empty()) {
        auto& [node, state] = st.top();
        if (state == 1) {
            pre.push_back(node->val);
            state = 2;
            if (node->left) st.push({node->left, 1});
        } else if (state == 2) {
            in.push_back(node->val);
            state = 3;
            if (node->right) st.push({node->right, 1});
        } else {
            post.push_back(node->val);
            st.pop();
        }
    }
    for (int x : pre) cout << x << " ";     // 1 2 4 5 3 6
    cout << endl;
    for (int x : in) cout << x << " ";      // 4 2 5 1 3 6
    cout << endl;
    for (int x : post) cout << x << " ";    // 4 5 2 6 3 1
    cout << endl;

    return 0;
}
