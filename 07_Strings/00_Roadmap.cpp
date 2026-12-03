/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         STRINGS + HASHING ROADMAP                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why a separate folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Strings are the MOST common input type in interviews
 *  ✔ They have their own tools: frequency arrays, hashing of strings,
 *    and fast pattern matching (KMP, Rabin-Karp, Z) that turn an
 *    O(n × m) search into O(n + m)
 *
 *  Already covered in other folders (read them too)
 *  ────────────────────────────────────────────────────────────────────────────
 *   TOPIC                              WHERE
 *   ─────────────────────────────────  ──────────────────────────────
 *   valid anagram, group anagrams      01_Array/09, 01_Array/10
 *   valid palindrome, is subsequence   02_TwoPointers/03, 02_TwoPointers/16
 *   longest substring w/o repeat,      03_SlidingWindow/06, 08, 09, 13
 *   min window, permutation in string
 *   longest palindromic substring      16_DP/25 (DP) and here 24 (expand)
 *   word break, edit distance, LCS     16_DP/14, 16_DP/24, 16_DP/22
 *   decode string                      10_StackQueue/11
 *   sort characters by frequency       13_Heap/16
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read in NUMBER order (00 → 25)
 *  ✔ 00 → 07 = theory,  08 → 25 = questions
 *  ✔ Each question: Problem → Example → HOW TO IDENTIFY (WHY?) →
 *    step-by-step table → Approaches → code (brute → best)
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        char & ASCII  →  std::string functions
 *                │
 *                ▼
 *        HASHING: count[26], unordered_map, "signature" keys
 *                │
 *                ▼
 *        simulation / parsing questions (atoi, roman, compression)
 *                │
 *                ▼
 *        ★ PATTERN MATCHING:  KMP (LPS array) │ Rabin-Karp (rolling
 *                             hash) │ Z-algorithm
 *                │
 *                ▼
 *        hard: shortest palindrome, longest duplicate substring
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 07)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_StringBasics.cpp            char, ASCII math, std::string inside
 *   02_STL_StringFunctions.cpp     substr, find, stringstream, to_string,
 *                                  stoi, reverse, sort, erase ...
 *   03_HashingForStrings.cpp       count[26], maps, sets, signature keys
 *   04_KMP.cpp                     ★ LPS array, why it never goes back
 *   05_RabinKarp.cpp               ★ rolling hash, collisions
 *   06_ZAlgorithm.cpp              Z array, the [l, r] box
 *   07_HowToIdentifyStrings.cpp    signals, keyword table, templates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (08 → 25)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : SIMULATION / PARSING
 *   ────────────────────────
 *   08_ReverseWords.cpp                  split + reverse
 *   09_LongestCommonPrefix.cpp           vertical scan / sort
 *   12_RomanToInteger.cpp                subtract rule (+ int → roman)
 *   13_StringToInteger.cpp               atoi, overflow checks
 *   14_StringCompression.cpp             read / write pointers
 *   15_CountAndSay.cpp                   run-length encoding
 *   16_MultiplyStrings.cpp               grade-school multiply
 *   17_AddStrings.cpp                    add from the right, carry
 *
 *   PATTERN 2 : HASHING / MAPPING
 *   ────────────────────────
 *   10_IsomorphicStrings.cpp             two-way char mapping
 *   11_WordPattern.cpp                   char ↔ word mapping
 *   18_RotateString.cpp                  s + s contains goal
 *
 *   PATTERN 3 : ★ PATTERN MATCHING
 *   ────────────────────────
 *   19_FindFirstOccurrence.cpp           KMP / Rabin-Karp / Z
 *   20_RepeatedSubstringPattern.cpp      LPS: n % (n - lps) == 0
 *   21_LongestHappyPrefix.cpp            LPS of the whole string
 *   22_ShortestPalindrome.cpp            LPS of s + "#" + reverse(s)
 *   23_RepeatedStringMatch.cpp           repeat, then KMP
 *   25_LongestDuplicateSubstring.cpp     binary search + rolling hash
 *
 *   PATTERN 4 : PALINDROMES
 *   ────────────────────────
 *   24_PalindromicSubstrings.cpp         expand around centre
 */
