/* =============================================================================
 * LYNDON / DUVAL — minimal rotation + Lyndon factorization
 * -----------------------------------------------------------------------------
 * USE WHEN
 *   - "find the lexicographically smallest rotation of s"  (Booth's problem)
 *   - "canonicalize a cyclic string" — e.g. dedupe necklaces / cyclic sequences:
 *     two cyclic strings are equal iff their minimal rotations are equal
 *   - you need the Lyndon factorization (rarer, but Duval gives it for free)
 *
 *   This replaces the naive "sort all n rotations" (O(n^2 log n)) and the
 *   "hash + compare" approach. It is 15 lines and always correct.
 *
 * COMPLEXITY : O(n) time, O(1) extra space (beyond the doubled string).
 *
 * DEFINITION (only needed if you care)
 *   A string is a LYNDON word if it is strictly smaller than all of its own
 *   proper suffixes. Duval's algorithm splits any string into a non-increasing
 *   sequence of Lyndon words: s = w1 w2 ... wk with w1 >= w2 >= ... >= wk.
 *   Running the same machinery on s+s finds the minimal rotation.
 *
 * HOW TO USE
 *      int i = minRotationIndex(s);   // 0-based start of the best rotation
 *      string best = minRotation(s);  // the rotated string itself
 *      auto f = duval(s);             // vector of {start, len} Lyndon factors
 *
 * GOTCHAS
 *   - minRotationIndex returns an INDEX into the original s. Build the string
 *     with (s+s).substr(i, n), not s.substr(i) — you need to wrap around.
 *   - Comparison is by raw char value, so uppercase < lowercase. If the problem
 *     wants case-insensitive order, normalize the string BEFORE calling.
 *   - For MAXIMAL rotation instead, flip the two comparisons (see the note in
 *     minRotationIndex) or negate the alphabet.
 *
 * CSES : Minimal Rotation
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>

using namespace std;

// 0-based index in s where the lexicographically smallest rotation begins.
// For MAXIMAL rotation: change `s[k] <= s[j]` to `s[k] >= s[j]`
//                       and  `s[k] <  s[j]` to `s[k] >  s[j]`.
int minRotationIndex(string s) {
    int n = s.size();
    if (n == 0) return 0;
    s += s;                       // work on the doubled string so rotations are substrings
    int i = 0, ans = 0;
    while (i < n) {
        ans = i;
        int j = i + 1, k = i;
        while (j < 2 * n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;   // mismatch upward: restart the candidate
            else k++;                 // tie: extend the match
            j++;
        }
        // Everything in [i, k] is dominated; skip past it in whole periods.
        while (i <= k) i += j - k;
    }
    return ans;
}

// The lexicographically smallest rotation itself.
string minRotation(const string &s) {
    int n = s.size();
    if (n == 0) return s;
    int i = minRotationIndex(s);
    return (s + s).substr(i, n);
}

// Lyndon factorization: s = w1 w2 ... wk with w1 >= w2 >= ... >= wk,
// each wi a Lyndon word. Returns {start, length} for each factor.
vector<pair<int, int> > duval(const string &s) {
    int n = s.size(), i = 0;
    vector<pair<int, int> > factors;
    while (i < n) {
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;
            else k++;
            j++;
        }
        // The Lyndon word has period (j - k); emit it as many times as it repeats.
        while (i <= k) {
            factors.push_back(make_pair(i, j - k));
            i += j - k;
        }
    }
    return factors;
}

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */

// Slow reference, used here only to prove the fast one is right.
string bruteMinRotation(const string &s) {
    string best = s;
    for (int i = 1; i < (int)s.size(); i++)
        best = min(best, (s + s).substr(i, s.size()));
    return best;
}

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    // --- the CSES-style use case --------------------------------------------
    string s = "acbacbc";
    cout << "s = " << s << "\n";
    cout << "minimal rotation starts at index " << minRotationIndex(s) << "\n";
    cout << "minimal rotation             = " << minRotation(s) << "\n\n";

    // --- Lyndon factorization ------------------------------------------------
    string t = "banana";
    cout << "Lyndon factorization of \"" << t << "\":\n  ";
    vector<pair<int, int> > f = duval(t);
    for (size_t i = 0; i < f.size(); i++)
        cout << t.substr(f[i].first, f[i].second) << (i + 1 < f.size() ? " | " : "");
    cout << "\n  (factors are non-increasing: b >= an >= an >= a)\n\n";

    // --- canonicalizing cyclic strings ---------------------------------------
    // "abcab" and "cababc"? No — same length needed. These two ARE rotations:
    string c1 = "abcde", c2 = "cdeab";
    cout << "\"" << c1 << "\" and \"" << c2 << "\" same cycle? "
         << (minRotation(c1) == minRotation(c2) ? "yes" : "no") << "\n";
    string c3 = "abced";
    cout << "\"" << c1 << "\" and \"" << c3 << "\" same cycle? "
         << (minRotation(c1) == minRotation(c3) ? "yes" : "no") << "\n\n";

    // --- brute-force cross-check --------------------------------------------
    const char *tests[] = {"a", "aa", "aab", "baaa", "abababab", "zzzaaa",
                           "acbacbc", "bbaaccaabb", "cabcabcab", ""};
    bool ok = true;
    for (int i = 0; i < 10; i++) {
        string x = tests[i];
        if (x.empty()) continue;
        if (minRotation(x) != bruteMinRotation(x)) {
            ok = false;
            cout << "MISMATCH on \"" << x << "\": fast=" << minRotation(x)
                 << " brute=" << bruteMinRotation(x) << "\n";
        }
    }
    cout << "brute-force cross-check: " << (ok ? "all passed" : "FAILED") << "\n";

    return 0;
}
