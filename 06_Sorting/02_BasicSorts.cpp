/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  02.  BUBBLE, SELECTION, INSERTION SORT                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  All three on  a = [5, 2, 4, 1, 3]
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  BUBBLE SORT  —  swap neighbours; the biggest "bubbles" to the end   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        pass 1:  [5 2] 4 1 3  → 2 5 4 1 3
 *                  2 [5 4] 1 3 → 2 4 5 1 3
 *                  2 4 [5 1] 3 → 2 4 1 5 3
 *                  2 4 1 [5 3] → 2 4 1 3 | 5     5 is in place
 *        pass 2:  2 4 1 3 | 5  → 2 1 3 | 4 5
 *        pass 3:  2 1 3 | 4 5  → 1 2 | 3 4 5
 *        pass 4:  1 2 | ...    → no swap → STOP early (sorted)
 *
 *  ✔ After pass i, the last i items are final
 *  ✔ "no swap in a pass" → already sorted → best case O(n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SELECTION SORT  —  pick the minimum, put it in front                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        i   unsorted part      min   swap         array after
 *        ─   ────────────────   ───   ──────────   ─────────────
 *        0   5 2 4 1 3           1    a[0]↔a[3]    1 | 2 4 5 3
 *        1   2 4 5 3             2    (itself)     1 2 | 4 5 3
 *        2   4 5 3               3    a[2]↔a[4]    1 2 3 | 5 4
 *        3   5 4                 4    a[3]↔a[4]    1 2 3 4 | 5
 *
 *  ✔ Always n²/2 comparisons (no early stop), only n - 1 swaps
 *  ✔ NOT stable: the long-distance swap can jump over an equal item
 *        [2a, 2b, 1] → swap 2a with 1 → [1, 2b, 2a]   order broken
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  INSERTION SORT  —  like sorting cards in your hand                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        take the next card, shift the bigger ones right, drop it in
 *
 *        i   key   sorted part before    shifts         after
 *        ─   ───   ──────────────────    ───────────    ──────────────
 *        1    2    [5]                   5 →            [2 5] 4 1 3
 *        2    4    [2 5]                 5 →            [2 4 5] 1 3
 *        3    1    [2 4 5]               5 → 4 → 2 →    [1 2 4 5] 3
 *        4    3    [1 2 4 5]             5 → 4 →        [1 2 3 4 5]
 *
 *  ✔ Nearly sorted input → very few shifts → close to O(n)
 *  ✔ Stable, in place, great for small arrays (std::sort uses it
 *    for small pieces)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Bubble sort with early stop
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& a) {
    int n = a.size();
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j + 1 < n - pass; j++)
            if (a[j] > a[j + 1]) { swap(a[j], a[j + 1]); swapped = true; }
        if (!swapped) break;                // already sorted
    }
}

int main() {

    vector<int> a = {5, 2, 4, 1, 3};
    bubbleSort(a);
    for (int x : a) cout << x << " ";
    cout << endl;                           // 1 2 3 4 5

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Selection sort ->  minimum of the rest goes to position i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int mn = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[mn]) mn = j;
        swap(a[i], a[mn]);
    }
}

int main() {

    vector<int> a = {5, 2, 4, 1, 3};
    selectionSort(a);
    for (int x : a) cout << x << " ";
    cout << endl;                           // 1 2 3 4 5

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Insertion sort ->  shift bigger items right, insert the key
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void insertionSort(vector<int>& a) {
    for (int i = 1; i < (int)a.size(); i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) {      // > (not >=) keeps it stable
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int main() {

    vector<int> a = {5, 2, 4, 1, 3};
    insertionSort(a);
    for (int x : a) cout << x << " ";
    cout << endl;                           // 1 2 3 4 5

    return 0;
}
