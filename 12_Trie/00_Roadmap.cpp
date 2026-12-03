/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       TRIE  (PREFIX TREE)  ROADMAP                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why a trie?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Stores MANY words so that all words sharing a prefix share the
 *    same path → "does any word start with 'pre'?" in O(len), no matter
 *    how many words are stored
 *  ✔ Used in: autocomplete, spell check, word games (Boggle / word
 *    search), IP routing, and the "binary trie" trick for max XOR
 *
 *  Already covered
 *  ────────────────────────────────────────────────────────────────────────────
 *   TOPIC                              WHERE
 *   ─────────────────────────────────  ──────────────────────────────
 *   basic Implement Trie               11_Tree/36 (here: deeper, file 04)
 *   max XOR of two numbers (bit trie)  17_BitManipulation/24
 *   word search I (backtracking)       08_Recursion/20
 *   word break (DP)                    16_DP/14 (here: with a trie, 15)
 *   longest common prefix              07_Strings/09
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read in NUMBER order (00 → 15)
 *  ✔ 00 → 03 = theory,  04 → 15 = questions
 *  ✔ Each question: Problem → Example → HOW TO IDENTIFY (WHY TRIE?) →
 *    trie picture + walk table → Approaches → code
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        node = 26 children + "word ends here" flag
 *                │
 *                ▼
 *        insert / search / startsWith  (+ counts, erase)
 *                │
 *                ▼
 *        prefix questions: replace words, autocomplete, longest word
 *                │
 *                ▼
 *        trie + DFS / backtracking: wildcard search, Word Search II
 *                │
 *                ▼
 *        special tries: suffix trie (distinct substrings),
 *                       bit trie (max XOR), reversed trie (stream)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 03)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_Introduction.cpp            picture, why prefixes share paths,
 *                                  trie vs hash set vs sorted array
 *   02_Implementation.cpp          array children vs map children,
 *                                  insert / search / startsWith,
 *                                  prefix counts, erase
 *   03_HowToIdentifyTrie.cpp       signals, keyword table, templates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (04 → 15)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : BASIC OPERATIONS
 *   ────────────────────────
 *   04_ImplementTrie.cpp                 insert, search, startsWith
 *   05_ImplementTrieII.cpp               count words / prefixes, erase
 *   12_MapSumPairs.cpp                   sum of values under a prefix
 *
 *   PATTERN 2 : PREFIX QUERIES
 *   ────────────────────────
 *   06_LongestWordInDictionary.cpp       every prefix must be a word
 *   08_ReplaceWords.cpp                  shortest root prefix
 *   09_SearchSuggestionsSystem.cpp       autocomplete, top 3
 *   14_StreamOfCharacters.cpp            trie of REVERSED words
 *
 *   PATTERN 3 : ★ TRIE + DFS / BACKTRACKING
 *   ────────────────────────
 *   07_AddAndSearchWord.cpp              '.' wildcard → DFS
 *   10_WordSearchII.cpp                  grid DFS guided by the trie
 *   15_WordBreakTrie.cpp                 DP + trie walk
 *
 *   PATTERN 4 : SPECIAL TRIES
 *   ────────────────────────
 *   11_CountDistinctSubstrings.cpp       insert every suffix
 *   13_MaxXorWithElement.cpp             offline queries + bit trie
 */
