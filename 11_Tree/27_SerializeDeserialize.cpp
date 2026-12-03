/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                27.  SERIALIZE AND DESERIALIZE BINARY TREE                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Preorder with null markers  Source : LeetCode 297
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ serialize(root)  → turn the tree into a string
 *  ✔ deserialize(str) → build the exact same tree back
 *  ✔ Real-world: save a tree to a file, send it over the network
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                 1
 *               /   \               preorder with "#" for null:
 *              2     3
 *                   / \             "1,2,#,#,3,4,#,#,5,#,#"
 *                  4   5
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "save / convert tree to string and back"
 *  ✔ Reason  : one traversal alone can't rebuild a tree... UNLESS we
 *    also write the NULLS. Preorder + null markers tells us exactly
 *    where each subtree ends. Reading it back uses the SAME preorder
 *    order: read value → build left → build right.
 *  ✔ Pattern : preorder DFS (or BFS level order) with "#"
 *
 *        reading "1,2,#,#,3,4,#,#,5,#,#" step by step:
 *
 *        1        → root 1, now build its left
 *        2        → 1.left = 2, build 2's left
 *        #        → 2.left = null
 *        #        → 2.right = null  (2 done, back to 1)
 *        3        → 1.right = 3
 *        4 # #    → 3.left = 4 (leaf)
 *        5 # #    → 3.right = 5 (leaf)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. preorder DFS + "#"            O(N)      O(N)
 *   2. level order BFS + "#"         O(N)      O(N)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Preorder DFS ->  write val or "#"; read back with a stringstream
│  ✔ Time O(N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <sstream>
#include <queue>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

void ser(Node* r, string& out) {
    if (!r) { out += "#,"; return; }
    out += to_string(r->val) + ",";
    ser(r->left, out);
    ser(r->right, out);
}

string serialize(Node* r) {
    string out;
    ser(r, out);
    return out;
}

Node* des(stringstream& ss) {
    string tok;
    getline(ss, tok, ',');
    if (tok == "#") return nullptr;
    Node* r = new Node(stoi(tok));
    r->left = des(ss);
    r->right = des(ss);
    return r;
}

Node* deserialize(const string& s) {
    stringstream ss(s);
    return des(ss);
}

int main() {

    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->right->left = new Node(4);
    root->right->right = new Node(5);

    string s = serialize(root);
    cout << s << endl;                      // 1,2,#,#,3,4,#,#,5,#,#,

    Node* copy = deserialize(s);
    cout << serialize(copy) << endl;        // 1,2,#,#,3,4,#,#,5,#,#,
    cout << copy->right->left->val << endl; // 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Level order BFS ->  "1,2,3,#,#,4,5,#,#,#,#" (LeetCode style)
│  ✔ Read back with a queue, two children per parent
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <sstream>
#include <queue>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

string serialize(Node* root) {
    string out;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* c = q.front(); q.pop();
        if (!c) { out += "#,"; continue; }
        out += to_string(c->val) + ",";
        q.push(c->left);
        q.push(c->right);
    }
    return out;
}

Node* deserialize(const string& s) {
    stringstream ss(s);
    string tok;
    getline(ss, tok, ',');
    if (tok == "#") return nullptr;
    Node* root = new Node(stoi(tok));
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* c = q.front(); q.pop();
        if (getline(ss, tok, ',') && tok != "#")
            q.push(c->left = new Node(stoi(tok)));
        if (getline(ss, tok, ',') && tok != "#")
            q.push(c->right = new Node(stoi(tok)));
    }
    return root;
}

int main() {

    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->right->left = new Node(4);
    root->right->right = new Node(5);

    string s = serialize(root);
    cout << s << endl;                      // 1,2,3,#,#,4,5,#,#,#,#,
    cout << serialize(deserialize(s)) << endl;  // 1,2,3,#,#,4,5,#,#,#,#,

    return 0;
}
