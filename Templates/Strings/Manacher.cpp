/* =============================================================================
 * MANACHER — every palindromic substring, in O(n)
 * -----------------------------------------------------------------------------
 * USE WHEN
 *   - "longest palindromic substring"
 *   - "count all palindromic substrings"
 *   - you need O(1) "is s[l..r] a palindrome?" after O(n) preprocessing
 *   - you need, for each center, how far the palindrome stretches
 *
 *   If the problem is about palindromes and n is up to 1e6, this is the answer.
 *   Reach for hashing instead only when you also need OTHER substring queries,
 *   or the string is being UPDATED (Manacher is static-only).
 *
 * COMPLEXITY : O(n) build, O(1) per query.
 *
 * WHAT YOU GET
 *   d1[i] = number of ODD-length palindromes centered exactly at i.
 *           The longest one has length 2*d1[i]-1 and spans [i-d1[i]+1, i+d1[i]-1].
 *           d1[i] is always >= 1 (a single character is a palindrome).
 *
 *   d2[i] = number of EVEN-length palindromes centered BETWEEN i-1 and i.
 *           The longest one has length 2*d2[i] and spans [i-d2[i], i+d2[i]-1].
 *           d2[i] can be 0 (when s[i-1] != s[i]).
 *
 *   The "center" indexing for d2 is the classic off-by-one trap. Remember it as:
 *   d2[i] looks LEFT from i. d2[0] is always 0.
 *
 * HOW TO USE
 *      Manacher M(s);
 *      M.longest();            // the actual longest palindrome (as a string)
 *      M.countPalindromes();   // total # of palindromic substrings
 *      M.isPal(l, r);          // O(1), inclusive 0-based bounds
 *
 * GOTCHAS
 *   - 0-based indexing everywhere. Inclusive [l, r].
 *   - countPalindromes() can overflow int (n=1e6 all-same chars -> ~2.5e11). ll.
 *   - Works on any alphabet, no 'a' offset assumed. Safe for digits/mixed case.
 *
 * CSES : Longest Palindrome, All Palindromes
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

struct Manacher {
    string s;
    vector<int> d1, d2;

    Manacher() {}
    Manacher(const string &_s) : s(_s) { build(); }

    void build() {
        int n = s.size();
        d1.assign(n, 0);
        d2.assign(n, 0);

        // ---- odd-length palindromes -------------------------------------
        // [l, r] is the palindrome found so far that reaches furthest right.
        // If i is inside it, we mirror: the palindrome at the mirrored center
        // (l+r-i) is a valid starting guess, capped so we don't run past r.
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
            d1[i] = k--;
            if (i + k > r) l = i - k, r = i + k;
        }

        // ---- even-length palindromes ------------------------------------
        // Same idea, shifted by one because the center sits between characters.
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
            while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
            d2[i] = k--;
            if (i + k > r) l = i - k - 1, r = i + k;
        }
    }

    // O(1): is s[l..r] (inclusive, 0-based) a palindrome?
    bool isPal(int l, int r) const {
        int len = r - l + 1;
        int c = (l + r) / 2;
        if (len & 1) return d1[c] >= (len + 1) / 2;
        return d2[c + 1] >= len / 2;
    }

    // Total number of palindromic substrings (occurrences at different
    // positions count separately). Each center contributes d1[i] + d2[i].
    long long countPalindromes() const {
        long long total = 0;
        for (int i = 0; i < (int)s.size(); i++) total += d1[i] + d2[i];
        return total;
    }

    // {start index, length} of the longest palindromic substring.
    pair<int, int> longestPos() const {
        int bestLen = 0, bestStart = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            if (2 * d1[i] - 1 > bestLen) bestLen = 2 * d1[i] - 1, bestStart = i - d1[i] + 1;
            if (2 * d2[i] > bestLen)     bestLen = 2 * d2[i],     bestStart = i - d2[i];
        }
        return {bestStart, bestLen};
    }

    string longest() const {
        pair<int, int> p = longestPos();
        return s.substr(p.first, p.second);
    }
};

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string s = "abacabad";
    Manacher M(s);

    cout << "s = " << s << "\n\n";

    // Longest palindromic substring -> "abacaba"
    cout << "longest palindrome : " << M.longest() << "\n";
    pair<int, int> p = M.longestPos();
    cout << "  starts at index " << p.first << ", length " << p.second << "\n\n";

    // Total palindromic substrings. For "abacabad": 8 singles + "aba","aca",
    // "aba" + "bacab" + "abacaba" = 13.
    cout << "total palindromic substrings : " << M.countPalindromes() << "\n\n";

    // O(1) range checks
    cout << "isPal(0, 6) [abacaba] : " << (M.isPal(0, 6) ? "yes" : "no") << "\n";
    cout << "isPal(0, 2) [aba]     : " << (M.isPal(0, 2) ? "yes" : "no") << "\n";
    cout << "isPal(0, 3) [abac]    : " << (M.isPal(0, 3) ? "yes" : "no") << "\n\n";

    // Reading the raw arrays: centers of "abacaba"
    cout << "d1 (odd centers)  : ";
    for (int x : M.d1) cout << x << ' ';
    cout << "\nd2 (even centers) : ";
    for (int x : M.d2) cout << x << ' ';
    cout << "\n\n";

    // Even-length palindromes show up in d2
    string t = "aabbaa";
    Manacher M2(t);
    cout << "t = " << t << "  -> longest = " << M2.longest()
         << ", count = " << M2.countPalindromes() << "\n";

    return 0;
}
