/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           03.  VALID PALINDROME                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Opposite ends               Source : LeetCode 125
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Ignore everything except letters and digits, ignore case.
 *    Is the string a palindrome (same forwards and backwards)?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "A man, a plan, a canal: Panama"  → true
 *        cleaned: "amanaplanacanalpanama"
 *
 *        a m a n a p l a n a c a n a l p a n a m a
 *        ▲ ─────────────────► ◄───────────────── ▲
 *        l        compare pairs moving inward    r
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "palindrome", "reads the same both ways"
 *  ✔ Reason  : a palindrome means s[l] == s[r] for every mirror pair.
 *    Two pointers from both ends check this with NO extra string.
 *    Skip non-alphanumeric characters as you go.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. clean copy + reverse compare  O(n)      O(n)
 *   2. two pointers, skip in place   O(n)      O(1)
 *
 *  Dry run of approach 2  ("race a car")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   l char   r char   equal?
 *   ──────   ──────   ──────────
 *   r        r        yes
 *   a        a        yes
 *   c        c        yes
 *   e        a        NO → false ✔   (spaces skipped automatically)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Clean copy ->  keep alnum in lowercase, compare with its reverse
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

bool isPalindrome(const string& s) {
    string t;
    for (char c : s)
        if (isalnum((unsigned char)c)) t += tolower((unsigned char)c);
    string rev(t.rbegin(), t.rend());
    return t == rev;
}

int main() {

    cout << boolalpha << isPalindrome("A man, a plan, a canal: Panama")
         << " " << isPalindrome("race a car") << endl;      // true false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two pointers (BEST) ->  skip non-alnum, compare lowercase
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

bool isPalindrome(const string& s) {
    int l = 0, r = (int)s.size() - 1;
    while (l < r) {
        if (!isalnum((unsigned char)s[l])) { l++; continue; }
        if (!isalnum((unsigned char)s[r])) { r--; continue; }
        if (tolower((unsigned char)s[l]) != tolower((unsigned char)s[r]))
            return false;
        l++; r--;
    }
    return true;
}

int main() {

    cout << boolalpha;
    cout << isPalindrome("A man, a plan, a canal: Panama") << endl;    // true
    cout << isPalindrome("race a car") << endl;                        // false
    cout << isPalindrome(" ") << endl;                                 // true

    return 0;
}
