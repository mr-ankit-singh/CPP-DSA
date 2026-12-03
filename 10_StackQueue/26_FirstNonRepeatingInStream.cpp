/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              26.  FIRST NON-REPEATING CHARACTER IN A STREAM               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Queue + frequency count  Source : GFG (classic)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Characters arrive one by one. After EACH character, print the
 *    first character (in arrival order) that has appeared only once
 *    so far, or '#' if none.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        stream = "aabc"     → "a#bb"
 *        stream = "zz"       → "z#"
 *
 *  How to identify  (WHY QUEUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "FIRST in arrival order" + data comes as a STREAM
 *    → FIFO order = queue
 *  ✔ Reason  : push each new char to the queue. The front is the
 *    oldest candidate. If the front's count became > 1, it is no longer
 *    unique → pop it (lazy removal). Each char is pushed / popped once
 *    → O(1) amortized per character.
 *
 *  Queue state step by step  ("aabc")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        ch  count after     pop front while count > 1   queue   answer
 *        ──  ─────────────   ─────────────────────────   ─────   ──────
 *        a   a:1             -                           a       a
 *        a   a:2             pop a, pop a                (empty) #
 *        b   a:2 b:1         -                           b       b
 *        c   a:2 b:1 c:1     -                           b c     b
 *
 *        output "a#bb" ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME per char    SPACE
 *   ───────────────────────────────  ───────────────  ──────
 *   1. scan the whole prefix         O(n)             O(n)
 *   2. queue + count (best)          O(1) amortized   O(26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  after each char, scan the prefix for count == 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "aabc", out;
    int cnt[26] = {0};
    for (int i = 0; i < (int)s.size(); i++) {
        cnt[s[i] - 'a']++;
        char ans = '#';
        for (int j = 0; j <= i; j++)
            if (cnt[s[j] - 'a'] == 1) { ans = s[j]; break; }
        out += ans;
    }
    cout << out << endl;                    // a#bb

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Queue + count (BEST) ->  pop the front while it repeats
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <queue>
using namespace std;

string firstNonRepeating(const string& s) {
    int cnt[26] = {0};
    queue<char> q;
    string out;
    for (char c : s) {
        cnt[c - 'a']++;
        q.push(c);
        while (!q.empty() && cnt[q.front() - 'a'] > 1) q.pop();
        out += q.empty() ? '#' : q.front();
    }
    return out;
}

int main() {

    cout << firstNonRepeating("aabc") << endl;      // a#bb
    cout << firstNonRepeating("zz") << endl;        // z#
    cout << firstNonRepeating("abcab") << endl;     // aaabc

    return 0;
}
