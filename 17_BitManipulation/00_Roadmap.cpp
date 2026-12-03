/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         BIT MANIPULATION ROADMAP                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why learn bits?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ The CPU works on bits directly → &, |, ^, <<, >> are the FASTEST
 *    operations it has (one clock cycle each)
 *  ✔ Many tricky questions become 2-line answers:
 *        is n a power of 2?        →  n > 0 && (n & (n - 1)) == 0
 *        the number that appears once (others twice) → XOR everything
 *        all subsets of n items    →  loop mask from 0 to 2ⁿ - 1
 *  ✔ A set of up to 64 small items fits in ONE number (bitmask)
 *    → used in bitmask DP, permissions, flags, chess engines
 *
 *  How to read this folder?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Read the files in NUMBER order (00 → 35)
 *  ✔ 00 → 09 = theory,  10 → 35 = questions (one question per file)
 *  ✔ Every trick is explained LINE BY LINE with the bits drawn out:
 *
 *          x       = 0 1 1 0 1 0 0 0      (104)
 *          x - 1   = 0 1 1 0 0 1 1 1
 *          ───────────────────────── &
 *          result  = 0 1 1 0 0 0 0 0      lowest 1 removed ✔
 *
 *  ✔ Every question file: Problem → Example → HOW TO IDENTIFY
 *    (WHY BITS?) → bit tables step by step → Approaches → code
 *  ✔ Tip: redo the bit tables on paper. Bits only "click" when you
 *    write them out by hand a few times.
 *
 *
 *  The big picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        binary numbers  →  6 operators  →  negative numbers
 *                                │
 *                                ▼
 *        basic tricks: check / set / clear / toggle the i-th bit
 *                                │
 *                                ▼
 *        ★ power-of-2 tricks:  x & (x - 1),  x & -x
 *        ★ XOR magic:  a ^ a = 0,  a ^ 0 = a
 *                                │
 *                                ▼
 *        built-ins (popcount ...)  →  bitmask = subset
 *                                │
 *                                ▼
 *        questions: counting bits, single number, XOR prefix,
 *                   bitmask subsets, bitmask DP
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THEORY  (00 → 09)                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   01_BinaryNumberSystem.cpp      decimal ↔ binary, place values,
 *                                  int = 32 bits
 *   02_BitwiseOperators.cpp        & | ^ ~ << >> with truth tables
 *   03_NegativeNumbers.cpp         sign bit, two's complement,
 *                                  -x = ~x + 1, overflow traps
 *   04_BasicBitTricks.cpp          check / set / clear / toggle bit i,
 *                                  masks, odd / even
 *   05_PowerOf2AndLowestBit.cpp    ★ x & (x-1) and x & -x (and WHY)
 *   06_XORMagic.cpp                ★ properties, swap, find unique,
 *                                  XOR of 1..n
 *   07_BuiltinsAndBitset.cpp       __builtin_popcount, ctz, clz,
 *                                  C++20 <bit>, std::bitset
 *   08_BitmaskSubsets.cpp          mask = subset, all subsets,
 *                                  submasks, set operations
 *   09_HowToIdentifyBits.cpp       signals, keyword table, templates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUESTIONS  (10 → 35)                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN 1 : SINGLE-BIT TRICKS
 *   ────────────────────────
 *   10_PowerOfTwo.cpp                    n & (n - 1) == 0
 *   11_PowerOfFour.cpp                   power of 2 + bit position mask
 *   12_NumberOf1Bits.cpp                 Kernighan: remove lowest 1
 *   13_CountingBits.cpp                  dp[i] = dp[i >> 1] + (i & 1)
 *   14_ReverseBits.cpp                   take last bit, push into ans
 *   15_NumberComplement.cpp              flip only the used bits
 *   16_HammingDistance.cpp               popcount(x ^ y)
 *   17_TotalHammingDistance.cpp          count per bit position
 *
 *   PATTERN 2 : ★ XOR
 *   ────────────────────────
 *   18_SingleNumber.cpp                  XOR everything
 *   19_MissingNumber.cpp                 XOR indexes and values
 *   20_SetMismatch.cpp                   missing + duplicate via XOR
 *   21_SingleNumberIII.cpp               split by a differing bit
 *   22_XorFrom1ToN.cpp                   pattern of 4, range L..R
 *   23_CountSubarraysXorK.cpp            prefix XOR + hash map
 *   24_MaximumXorOfTwoNumbers.cpp        greedy bit by bit
 *
 *   PATTERN 3 : COUNT EACH BIT POSITION
 *   ────────────────────────
 *   25_SingleNumberII.cpp                count bits mod 3
 *   26_LargestCombinationAND.cpp         max count of one bit
 *   27_BitwiseAndOfRange.cpp             common prefix
 *   28_MinFlipsAorBEqualsC.cpp           compare bit by bit
 *
 *   PATTERN 4 : ARITHMETIC WITH BITS
 *   ────────────────────────
 *   29_SumOfTwoIntegers.cpp              ^ = sum, & << 1 = carry
 *   30_DivideTwoIntegers.cpp             subtract shifted divisor
 *   31_PowXN.cpp                         fast power via bits of n
 *   32_GrayCode.cpp                      i ^ (i >> 1)
 *
 *   PATTERN 5 : ★ BITMASK = SUBSET
 *   ────────────────────────
 *   33_SubsetsBitmask.cpp                mask 0 .. 2ⁿ - 1
 *   34_MaxProductWordLengths.cpp         word → 26-bit mask
 *   35_BitmaskDP_TSP.cpp                 dp[mask][last]
 */
