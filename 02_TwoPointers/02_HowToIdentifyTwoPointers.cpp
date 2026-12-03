/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  HOW TO IDENTIFY A TWO POINTERS QUESTION                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ SIGNAL 1 — "sorted array" + "pair / triplet / sum"
 *  ✔ SIGNAL 2 — compare / match from BOTH ENDS (palindrome, reverse,
 *    container, trapping water)
 *  ✔ SIGNAL 3 — "in place", "O(1) extra space", "remove / move /
 *    partition" while keeping order
 *  ✔ SIGNAL 4 — "merge two sorted", "is subsequence", walk two lists
 *  ✔ SIGNAL 5 — linked list: "cycle", "middle", "kth from end"
 *    (slow / fast)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KEYWORD → KIND TABLE                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            KIND             FILE
 *   ─────────────────────────────────  ───────────────  ─────────
 *   palindrome                         opposite ends    03
 *   sorted + two sum                   opposite ends    04
 *   remove / move elements in place    read / write     05, 06
 *   merge sorted arrays                two arrays       07
 *   sort 0 / 1 / 2                     3 pointers       08
 *   3Sum / 4Sum                        sort + fix + 2P  09, 15
 *   max area between lines             opposite ends    10
 *   trapped water                      opposite ends    11
 *   cycle / duplicate in 1..n          slow / fast      12, 13
 *   squares of sorted (with negatives) opposite ends    14
 *   subsequence check                  two strings      16
 *   pair up heaviest + lightest        sort + ends      17
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DECISION FLOW                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                 Can I compare pairs smartly?
 *                            │
 *          sorted (or can sort without losing what I need)?
 *               ┌── YES ──────┴────── NO ──┐
 *               ▼                          ▼
 *        pair / k-sum / ends?        in-place filter / partition?
 *        → OPPOSITE ENDS             → READ / WRITE pointers
 *                                    linked list / cycle?
 *                                    → SLOW / FAST
 *                                    otherwise → hash map
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  TWO POINTERS vs SLIDING WINDOW vs HASH MAP                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   QUESTION SHAPE                         BEST TOOL
 *   ─────────────────────────────────────  ───────────────────────────
 *   pair in SORTED array                   two pointers (O(1) space)
 *   pair in UNSORTED array, need index     hash map
 *   contiguous subarray with a condition   sliding window (l and r
 *   (all positive / counts of chars)       both move RIGHT only)
 *   subarray sum = k with negatives        prefix sum + hash map
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  COMMON MISTAKES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Using opposite-end pointers on an UNSORTED array
 *  ⚠ 3Sum: forgetting to skip duplicates → repeated triplets
 *  ⚠ while (l <= r) vs while (l < r): a pair needs two DIFFERENT
 *    indexes → l < r
 *  ⚠ Sum overflow in 4Sum → use long long
 *  ⚠ Floyd: check fast && fast->next before moving fast twice
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  TEMPLATES  (below)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  KIND 1: opposite ends ->  while (l < r) { decide; l++ or r-- }
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 7, 11, 15};
    int target = 18, l = 0, r = a.size() - 1;
    while (l < r) {
        int s = a[l] + a[r];
        if (s == target) break;
        (s < target) ? l++ : r--;
    }
    cout << l << " " << r << endl;          // 1 2

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  KIND 2: read / write ->  for (fast...) if (keep) a[slow++] = a[fast]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {3, 2, 2, 3, 4};
    int val = 3, slow = 0;
    for (int fast = 0; fast < (int)a.size(); fast++)
        if (a[fast] != val) a[slow++] = a[fast];
    cout << "new length " << slow << ": ";
    for (int i = 0; i < slow; i++) cout << a[i] << " ";
    cout << endl;                           // new length 3: 2 2 4

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  KIND 2b: slow / fast speeds ->  middle of a list in one pass
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

int main() {

    Node* head = new Node(1);
    Node* t = head;
    for (int v = 2; v <= 5; v++) { t->next = new Node(v); t = t->next; }

    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;                  // 1 step
        fast = fast->next->next;            // 2 steps
    }
    cout << "middle = " << slow->val << endl;   // middle = 3

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  KIND 3: two arrays ->  move the pointer with the smaller value
│  ✔ Example: common elements of two sorted arrays
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> A = {1, 2, 4, 5, 7}, B = {2, 3, 5, 7, 9};
    int i = 0, j = 0;
    while (i < (int)A.size() && j < (int)B.size()) {
        if (A[i] == B[j]) { cout << A[i] << " "; i++; j++; }
        else if (A[i] < B[j]) i++;
        else j++;
    }
    cout << endl;                           // 2 5 7

    return 0;
}
