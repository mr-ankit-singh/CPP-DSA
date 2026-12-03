/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            10.  GROUP ANAGRAMS                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Hash map with a signature   Source : LeetCode 49
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Group the words that are anagrams of each other
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        ["eat", "tea", "tan", "ate", "nat", "bat"]
 *
 *        word   sorted key       groups
 *        ────   ──────────       ───────────────────────
 *        eat    aet   ──┐
 *        tea    aet   ──┼──►     [eat, tea, ate]
 *        ate    aet   ──┘
 *        tan    ant   ──┬──►     [tan, nat]
 *        nat    ant   ──┘
 *        bat    abt   ─────►     [bat]
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "group" items that are "the same" in some way
 *  ✔ Technique : build a SIGNATURE (key) that is equal for all items
 *    of one group, then use hash map<key, list of items>.
 *        key = sorted word            (O(L log L))
 *        key = count of 26 letters    (O(L))  e.g. "1#0#0#...#1#"
 *
 *  Approaches  (n words, length L)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                SPACE
 *   ───────────────────────────────  ──────────────────  ──────
 *   1. compare every pair            O(n² × L)           O(n)
 *   2. map<sorted word, group>       O(n × L log L)      O(nL)
 *   3. map<letter count, group>      O(n × L)            O(nL)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sorted word as key ->  unordered_map<string, vector<string>>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

int main() {

    vector<string> words = {"eat", "tea", "tan", "ate", "nat", "bat"};
    map<string, vector<string>> groups;     // map → stable print order
    for (auto& w : words) {
        string key = w;
        sort(key.begin(), key.end());
        groups[key].push_back(w);
    }
    for (auto& [key, list] : groups) {
        for (auto& w : list) cout << w << " ";
        cout << "| ";
    }
    cout << endl;                           // bat | eat tea ate | tan nat |

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Letter count as key ->  "count of a # count of b # ..." in O(L)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <map>
using namespace std;

int main() {

    vector<string> words = {"eat", "tea", "tan", "ate", "nat", "bat"};
    map<string, vector<string>> groups;
    for (auto& w : words) {
        int cnt[26] = {0};
        for (char c : w) cnt[c - 'a']++;
        string key;
        for (int c : cnt) key += to_string(c) + "#";
        groups[key].push_back(w);
    }
    cout << groups.size() << " groups" << endl;     // 3 groups

    return 0;
}
