# String Templates — pick the right black box

Every file here is standalone: explicit `#include`s (no `bits/stdc++.h`), a header
block explaining **when to reach for it**, and a `main()` demo that compiles and
runs. Delete the demo below the `DEMO` line when you paste into a solution.

```bash
g++ -std=c++17 -O2 -Wall "Suffix Array and LCP.cpp" -o sa && ./sa
```

---

## 1. Symptom → template

Scan this column first. Match the phrasing in the statement, not the theory.

| The statement says… | Reach for | File |
|---|---|---|
| "find the pattern in the text" (one pattern) | prefix function or Z | `Kmp.cpp`, `Z algorithm.cpp` |
| "find **k** patterns in the text" | Aho-Corasick | `AhoCorasick.cpp` |
| "borders" / "prefix that is also a suffix" | prefix function | `Kmp.cpp` |
| "period" / "smallest repeating unit" | prefix function | `Kmp.cpp` |
| "longest palindromic substring" | Manacher | `Manacher.cpp` |
| "count **all** palindromic substrings" | Manacher | `Manacher.cpp` |
| "count **distinct** palindromes" | eertree | `PalindromicTree.cpp` |
| "count **distinct** substrings" | SAM or SA+LCP | `SuffixAutomaton.cpp`, `Suffix Array and LCP.cpp` |
| "how many times does X occur" | SAM | `SuffixAutomaton.cpp` |
| "longest substring appearing twice" | SA+LCP | `Suffix Array and LCP.cpp` |
| "longest common substring of two strings" | SAM | `SuffixAutomaton.cpp` |
| "k-th lexicographically smallest **substring**" | SAM | `SuffixAutomaton.cpp` |
| "k-th smallest **suffix**" / sorted suffix order | SA | `Suffix Array and LCP.cpp` |
| "smallest rotation" / cyclic canonical form | Duval | `MinimalRotation.cpp` |
| "words from a dictionary" / prefix counting | trie | `Trie.cpp` |
| "build a string that avoids / contains X" | KMP automaton + DP | `Kmp.cpp` → `buildAutomaton` |
| compare two substrings fast, problem is weird | hashing | `Hashing (substring).cpp` |
| the string keeps **changing** | rolling hash, or hash + segment tree | `Hashing.cpp`, `HashingSegmentTree.cpp` |

### The three ambiguous pairs

**Z vs prefix function** — same power, different angle. Z answers *"match starting
at i"*; prefix function answers *"border ending at i"*. Borders, periods, and DP
automata are natural in prefix function. Know one cold rather than both loosely.

**SAM vs suffix array** — SAM for *counting* and *automaton walking* (distinct
substrings, occurrences, k-th substring, LCS). SA for anything needing the
*sorted order of suffixes* or *ranges of LCP*. SAM is usually shorter to write.

**Manacher vs eertree** — Manacher counts palindromes by *position* and gives
O(1) `isPal(l, r)`. Eertree gives one node per *distinct* palindrome plus
per-palindrome occurrence counts. If the word "distinct" is in the statement,
use the eertree.

---

## 2. What's in each file

| File | Gives you | Build | Query |
|---|---|---|---|
| `Kmp.cpp` | prefix function, matching, borders, periods, prefix occurrence counts, **KMP automaton** | O(n) | O(1) |
| `Z algorithm.cpp` | z array, matching, borders, periods | O(n) | O(1) |
| `Manacher.cpp` | `d1`/`d2`, longest palindrome, count, **O(1) `isPal(l,r)`** | O(n) | O(1) |
| `PalindromicTree.cpp` | distinct palindromes, per-palindrome occurrences | O(n·26) | O(1) |
| `Trie.cpp` | insert / contains / countWord / countPrefix, `walk` for DP | O(\|w\|) | O(\|w\|) |
| `AhoCorasick.cpp` | multi-pattern occurrence counts | O(Σ\|p\|·26) | O(\|text\|) |
| `SuffixAutomaton.cpp` | distinct substrings, occurrences, first position, k-th substring, LCS | O(n·26) | O(\|p\|) |
| `Suffix Array and LCP.cpp` | `sa`, `rnk`, `lcp`, distinct substrings, longest repeated, pattern range | O(n log n) | O(\|p\| log n) |
| `Hashing (substring).cpp` | O(1) hash of any `s[l..r]`, substring equality, `lcp` by binary search | O(n) | O(1) |
| `Hashing.cpp` | rolling hash over a **mutating** deque of chars | O(1)/op | O(1) |
| `HashingSegmentTree.cpp` | hash of a string with **point updates** | O(n) | O(log n) |
| `Hashing Treap.cpp` | hash with insert/erase in the middle | O(n) | O(log n) |
| `MinimalRotation.cpp` | minimal rotation, Lyndon factorization | O(n) | — |
| `SuffixArray.cpp` | ⚠️ superseded — see note below | | |
| `get_words.cpp` | split a line on whitespace | | |

> ⚠️ **`SuffixArray.cpp` is superseded by `Suffix Array and LCP.cpp`.** The old
> one takes `string&` and appends `'$'` to *your* string as a side effect, and
> has no LCP. Use the newer file; consider deleting the old one so you can't
> grab the wrong one under time pressure.

---

## 3. CSES String Section → template

| # | Problem | Template |
|---|---|---|
| 1 | Word Combinations | `Trie.cpp` + DP (demo shows exactly this) |
| 2 | String Matching | `Kmp.cpp` / `Z algorithm.cpp` → `matchAll` |
| 3 | Finding Borders | `Kmp.cpp` → `borders` |
| 4 | Finding Periods | `Z algorithm.cpp` → `periodsZ` |
| 5 | Minimal Rotation | `MinimalRotation.cpp` → `minRotation` |
| 6 | Longest Palindrome | `Manacher.cpp` → `longest` |
| 7 | All Palindromes | `Manacher.cpp` / `PalindromicTree.cpp` |
| 8 | Required Substring | `Kmp.cpp` → `buildAutomaton` + DP (demo shows this) |
| 9 | Palindrome Queries | `HashingSegmentTree.cpp` (forward + reverse) |
| 10 | Finding Patterns | `AhoCorasick.cpp` or `SuffixAutomaton.cpp` → `contains` |
| 11 | Counting Patterns | `SuffixAutomaton.cpp` → `occurrencesOf` |
| 12 | Pattern Positions | `Suffix Array and LCP.cpp` → `occurrences` |
| 13 | Distinct Substrings | `SuffixAutomaton.cpp` → `distinctSubstrings` |
| 14 | Distinct Subsequences | plain DP — not a string-algorithm problem |
| 15 | Repeating Substring | `Suffix Array and LCP.cpp` → `longestRepeated` |
| 16 | String Functions | `Z algorithm.cpp` + `Kmp.cpp` (print both arrays) |
| 17 | Inverse Suffix Array | `Suffix Array and LCP.cpp` → `rnk` |
| 18 | String Transform | `Suffix Array and LCP.cpp` (BWT via `sa`) |
| 19 | Substring Order I | `SuffixAutomaton.cpp` → `kthSubstring` |
| 20 | Substring Order II | `SuffixAutomaton.cpp` + counts on the DAG |
| 21 | Substring Distribution | `Suffix Array and LCP.cpp` (lcp histogram) |

---

## 4. Traps that cost real penalty time

1. **Alphabet.** `Trie`, `AhoCorasick`, `SuffixAutomaton`, `PalindromicTree` all
   hardcode `'a'..'z'`. Digits or uppercase in the input → change `ALPHA`/`ord`.
   This is the single most common silent WA in this folder.
2. **The `'#'` separator** in `matchAll`. If `'#'` can appear in the input, change
   it to `'\1'`. No error, just wrong answers.
3. **Suffix array indices.** A `'$'` sentinel is appended, so the arrays are
   length `n+1` and real suffixes start at index **1**. `SA.n` is the original
   length; `SA.sa.size()` is `n+1`.
4. **`countOccurrences()` / `calcOccurrences()` exactly once**, after the
   structure is fully built. Calling twice double-counts.
5. **Eertree nodes start at 3.** Nodes 1 and 2 are the two sentinel roots.
6. **Overflow.** `distinctSubstrings()` overflows `int` at n ≈ 1e5. Palindrome
   counts overflow too. Use `long long`.
7. **Hash comparison across objects** only works when the bases match.
   `Hashing (substring).cpp` draws its bases once per program run, so every
   object in one run is comparable — including the reverse-string one you build
   for palindrome checks.
8. **Manacher's `d2` looks LEFT**: `d2[i]` is centered between `i-1` and `i`, and
   `d2[0]` is always 0.

---

## 5. Drill order

If you're building recall from scratch, this order gives the most coverage per hour:

1. prefix function + Z (they unlock borders, periods, matching)
2. substring hashing (the universal fallback)
3. trie → Aho-Corasick (same structure, one adds failure links)
4. Manacher
5. suffix array + LCP
6. suffix automaton
7. eertree, Duval (narrow, but each solves problems nothing else does cheaply)
