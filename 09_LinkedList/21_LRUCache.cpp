/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              21.  LRU CACHE                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Hash map + doubly linked list  Source : LeetCode 146
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Design a cache with a fixed capacity:
 *        get(key)        → value, or -1. Marks the key as RECENTLY USED.
 *        put(key, value) → insert / update. If the cache is full, first
 *                          remove the LEAST RECENTLY USED key.
 *    Both must be O(1).
 *  ✔ Real-world: browser cache, CPU cache, database page cache
 *
 *  Example  (capacity 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        put(1,1)    cache: [1]
 *        put(2,2)    cache: [2, 1]          (front = most recent)
 *        get(1) = 1  cache: [1, 2]          1 moves to the front
 *        put(3,3)    full → remove LRU = 2 → [3, 1]
 *        get(2) = -1
 *        put(4,4)    full → remove LRU = 1 → [4, 3]
 *        get(1) = -1,  get(3) = 3,  get(4) = 4
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "design", "O(1) get and put", "least recently used"
 *  ✔ We need TWO things in O(1):
 *        find a key              → HASH MAP  key → node
 *        keep USAGE ORDER, move  → DOUBLY LINKED LIST (move a node to
 *        any node to the front,    the front or remove the back in O(1)
 *        drop the oldest           because each node knows its prev)
 *  ✔ Neither alone works: a map has no order; a list has no O(1) find.
 *
 *  The structure
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        hash map:   1 ──┐     3 ──┐
 *                        ▼         ▼
 *        list:  [HEAD] ⇄ (3,3) ⇄ (1,1) ⇄ [TAIL]
 *                       most recent     least recent → evict from here
 *
 *        get(1): map finds node (1,1) → unlink it → insert after HEAD
 *        [HEAD] ⇄ (1,1) ⇄ (3,3) ⇄ [TAIL]
 *
 *        put(4,4) when full: remove TAIL->prev = (3,3), erase key 3
 *        from the map, insert (4,4) after HEAD
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         get       put       SPACE
 *   ───────────────────────────────  ────────  ────────  ──────
 *   1. vector of pairs (scan)        O(n)      O(n)      O(n)
 *   2. own doubly list + map         O(1)      O(1)      O(n)
 *   3. std::list + map + splice      O(1)      O(1)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Vector, front = most recent ->  simple but O(n) per operation
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class LRUCache {
    int cap;
    vector<pair<int, int>> v;               // front = most recent
public:
    LRUCache(int c) : cap(c) {}
    int get(int key) {
        for (int i = 0; i < (int)v.size(); i++)
            if (v[i].first == key) {
                auto kv = v[i];
                v.erase(v.begin() + i);
                v.insert(v.begin(), kv);
                return kv.second;
            }
        return -1;
    }
    void put(int key, int val) {
        if (get(key) != -1) { v[0].second = val; return; }
        if ((int)v.size() == cap) v.pop_back();     // evict LRU
        v.insert(v.begin(), {key, val});
    }
};

int main() {

    LRUCache c(2);
    c.put(1, 1); c.put(2, 2);
    cout << c.get(1) << " ";
    c.put(3, 3);
    cout << c.get(2) << " ";
    c.put(4, 4);
    cout << c.get(1) << " " << c.get(3) << " " << c.get(4) << endl;
    // 1 -1 -1 3 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Own doubly list + hash map (BEST to explain) ->  sentinels HEAD/TAIL
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
using namespace std;

class LRUCache {
    struct Node {
        int key, val;
        Node *prev = nullptr, *next = nullptr;
        Node(int k, int v) : key(k), val(v) {}
    };
    int cap;
    unordered_map<int, Node*> mp;
    Node *head, *tail;                      // sentinels

    void unlink(Node* x) {
        x->prev->next = x->next;
        x->next->prev = x->prev;
    }
    void pushFront(Node* x) {               // right after head
        x->next = head->next;
        x->prev = head;
        head->next->prev = x;
        head->next = x;
    }

public:
    LRUCache(int c) : cap(c) {
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->prev = head;
    }
    int get(int key) {
        auto it = mp.find(key);
        if (it == mp.end()) return -1;
        unlink(it->second);
        pushFront(it->second);              // now most recent
        return it->second->val;
    }
    void put(int key, int val) {
        if (mp.count(key)) {
            mp[key]->val = val;
            get(key);                       // move to the front
            return;
        }
        if ((int)mp.size() == cap) {
            Node* lru = tail->prev;         // least recently used
            unlink(lru);
            mp.erase(lru->key);
            delete lru;
        }
        Node* x = new Node(key, val);
        pushFront(x);
        mp[key] = x;
    }
};

int main() {

    LRUCache c(2);
    c.put(1, 1); c.put(2, 2);
    cout << c.get(1) << " ";
    c.put(3, 3);
    cout << c.get(2) << " ";
    c.put(4, 4);
    cout << c.get(1) << " " << c.get(3) << " " << c.get(4) << endl;
    // 1 -1 -1 3 4

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  std::list + map + splice ->  splice moves a node to the front in O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <unordered_map>
using namespace std;

class LRUCache {
    int cap;
    list<pair<int, int>> items;             // front = most recent
    unordered_map<int, list<pair<int, int>>::iterator> pos;
public:
    LRUCache(int c) : cap(c) {}
    int get(int key) {
        auto it = pos.find(key);
        if (it == pos.end()) return -1;
        items.splice(items.begin(), items, it->second);     // to front
        return it->second->second;
    }
    void put(int key, int val) {
        if (get(key) != -1) { items.front().second = val; return; }
        if ((int)items.size() == cap) {
            pos.erase(items.back().first);
            items.pop_back();
        }
        items.push_front({key, val});
        pos[key] = items.begin();
    }
};

int main() {

    LRUCache c(2);
    c.put(1, 1); c.put(2, 2);
    cout << c.get(1) << " ";
    c.put(3, 3);
    cout << c.get(2) << " ";
    c.put(4, 4);
    cout << c.get(1) << " " << c.get(3) << " " << c.get(4) << endl;
    // 1 -1 -1 3 4

    return 0;
}
