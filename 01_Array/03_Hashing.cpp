/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 HASHING  —  unordered_map / unordered_set                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is hashing?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A hash function turns a KEY into a bucket index. Then insert,
 *    find and erase take O(1) on average.
 *  ✔ In C++:
 *        unordered_set<int>       → "have I seen x?"
 *        unordered_map<int, int>  → key → value (count, index, ...)
 *
 *        key "apple" ──► hash() ──► 7 ──► bucket 7 → ("apple", 3)
 *
 *              bucket:  0    1    2   ...   7          ...
 *                      [ ]  [ ]  [ ]       [apple:3]
 *                                           [grape:1]  ◄ collision:
 *                                                        same bucket
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  WHY HASHING IS EVERYWHERE IN ARRAY QUESTIONS                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ It turns an O(n) search into O(1) → many O(n²) brute forces
 *    become O(n)
 *
 *        brute force:  for each i, search the rest for something  O(n²)
 *        hashing    :  for each i, ask the hash map in O(1)        O(n)
 *
 *  ✔ The 3 classic uses:
 *        1) FREQUENCY count   → map[x]++
 *        2) SEEN before?      → set.count(x)
 *        3) REMEMBER index    → map[value] = index
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  unordered vs ordered (map / set)                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE             unordered_map / set     map / set
 *   ──────────────────  ──────────────────────  ──────────────────────
 *   inside              hash table              red-black tree
 *   find / insert       O(1) average            O(log n)
 *   worst case          O(n) (bad hashing)      O(log n)
 *   keeps order         NO                      YES (sorted)
 *   key types           need std::hash          need operator<
 *                       (pair needs custom)     (pair works)
 *
 *  ✔ Need order / lower_bound → map.  Otherwise → unordered_map
 *  ✔ Keys are small ints (0..1e6) or 'a'..'z' → a plain ARRAY / vector
 *    as a counter is even faster:  int cnt[26] = {0};
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  PITFALLS                                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ mp[key] CREATES the key with value 0 if missing. Use
 *    mp.count(key) or mp.find(key) just to check.
 *  ⚠ unordered_map<pair<int,int>, int> does NOT compile without a
 *    custom hash → use map<pair<int,int>, int> or encode the pair as
 *    one long long:  key = (long long)a * BIG + b
 *  ⚠ Iterating an unordered_map gives a RANDOM order
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Frequency count ->  map[x]++
│  ✔ Real-world: votes per candidate
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <map>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<string> votes = {"Riya", "Aman", "Riya", "Zoya", "Riya", "Aman"};
    map<string, int> cnt;                   // map → sorted print
    for (auto& v : votes) cnt[v]++;

    for (auto& [party, c] : cnt) cout << party << ":" << c << " ";
    cout << endl;                           // Aman:2 Riya:3 Zoya:1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Seen before? ->  unordered_set, first repeated element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {4, 7, 2, 7, 4};
    unordered_set<int> seen;
    for (int x : a) {
        if (seen.count(x)) {
            cout << "first repeat = " << x << endl;     // first repeat = 7
            break;
        }
        seen.insert(x);
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Remember index ->  map[value] = index (used in Two Sum)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 7, 11, 15};
    int target = 18;
    unordered_map<int, int> pos;            // value → index
    for (int i = 0; i < (int)a.size(); i++) {
        if (pos.count(target - a[i])) {
            cout << pos[target - a[i]] << " " << i << endl;     // 1 2
            break;
        }
        pos[a[i]] = i;
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Array as a hash ->  int cnt[26] for lowercase letters
│  ✔ Faster than unordered_map when keys are small
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "banana";
    int cnt[26] = {0};
    for (char c : s) cnt[c - 'a']++;

    for (int i = 0; i < 26; i++)
        if (cnt[i]) cout << char('a' + i) << cnt[i] << " ";
    cout << endl;                           // a3 b1 n2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  mp[key] trap ->  reading with [] creates the key
│  ✔ Use count() / find() when you only want to check
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
using namespace std;

int main() {

    unordered_map<int, int> mp;
    mp[1] = 10;

    if (mp[5] == 0) cout << "5 not there?" << endl;     // 5 not there?
    cout << "size = " << mp.size() << endl;             // size = 2 (!)

    unordered_map<int, int> mp2 = {{1, 10}};
    if (!mp2.count(5)) cout << "5 not there" << endl;   // 5 not there
    cout << "size = " << mp2.size() << endl;            // size = 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Pair as a key ->  map<pair<int,int>,int> or encode into long long
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <unordered_map>
using namespace std;

int main() {

    map<pair<int, int>, int> visits;        // works out of the box
    visits[{2, 3}]++;
    visits[{2, 3}]++;
    cout << visits[{2, 3}] << endl;         // 2

    unordered_map<long long, int> fast;     // encode (r, c)
    auto key = [](int r, int c) { return (long long)r * 1000003 + c; };
    fast[key(2, 3)] = 7;
    cout << fast[key(2, 3)] << endl;        // 7

    return 0;
}
