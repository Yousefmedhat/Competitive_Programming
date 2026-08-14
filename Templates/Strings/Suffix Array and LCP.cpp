/* =============================================================================
 * SUFFIX ARRAY + LCP (Kasai) — all suffixes in sorted order
 * -----------------------------------------------------------------------------
 * WHAT YOU GET
 *   sa[i]  = starting index of the i-th smallest suffix.
 *   rank[i]= position of the suffix starting at i, inside sa. (inverse of sa)
 *   lcp[i] = longest common prefix of sa[i-1] and sa[i].   lcp[0] = 0.
 *
 *   The whole point: ADJACENT suffixes in sa share the most. Any question about
 *   "common prefixes" becomes a question about ranges of the lcp array.
 *
 * USE WHEN
 *   - count DISTINCT substrings           -> n(n+1)/2 - sum(lcp)
 *   - longest REPEATED substring          -> max(lcp)
 *   - k-th smallest suffix / suffix order -> read sa directly
 *   - longest common substring of 2+ strings (concatenate with separators)
 *   - "pattern positions in sorted order"
 *
 *   SA vs SAM: use SA when the problem cares about SORTED ORDER of suffixes or
 *   about lcp RANGES. Use SAM for counting and automaton walks. If the problem
 *   says "lexicographically k-th" about SUFFIXES, that's SA.
 *
 * COMPLEXITY : O(n log n) build (radix-sorted doubling), O(n) for Kasai's LCP.
 *              n = 1e6 is comfortable.
 *
 * HOW TO USE
 *      SuffixArray SA(s);
 *      SA.sa, SA.rnk, SA.lcp        // the three arrays
 *      SA.distinctSubstrings();
 *      SA.longestRepeated();
 *      SA.occurrences(pat);         // {first, last} range in sa, or {-1,-1}
 *
 * GOTCHAS  (this is where suffix arrays actually bite)
 *   - A SENTINEL '$' is appended internally. It is smaller than every letter,
 *     so sa[0] is ALWAYS the sentinel-only suffix. The arrays therefore have
 *     length n+1, and REAL suffixes live at indices 1..n.
 *     `SA.n` is the ORIGINAL length; `SA.sa.size()` is n+1. Mixing these up is
 *     the classic off-by-one here.
 *   - The input string is NOT modified (unlike the old version of this template,
 *     which took `string&` and appended '$' to the caller's string).
 *   - lcp[i] pairs sa[i-1] with sa[i], so valid indices are 1..n.
 *   - For longest common substring of two strings, join as a + '\1' + b and
 *     make sure the separator is smaller than every real character and unique.
 *
 * CSES : Distinct Substrings, Repeating Substring, Pattern Positions,
 *        Substring Order I / II, Inverse Suffix Array
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <utility>

using namespace std;

struct SuffixArray {
    int n;                 // length of the ORIGINAL string (without sentinel)
    string s;              // original string (sentinel is not stored here)
    vector<int> sa, rnk, lcp;

    SuffixArray() : n(0) {}
    SuffixArray(const string &_s) { build(_s); }

    void build(const string &_s) {
        s = _s;
        n = s.size();
        string t = s;
        t += '$';                       // sentinel: smaller than any letter
        int m = t.size();

        sa.assign(m, 0);
        vector<int> c(m), cnt(max(256, m) + 1, 0), tmp(m);

        // ---- initial sort by single character (counting sort) ---------------
        for (int i = 0; i < m; i++) cnt[(unsigned char)t[i]]++;
        for (int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
        for (int i = m - 1; i >= 0; i--) sa[--cnt[(unsigned char)t[i]]] = i;

        c[sa[0]] = 0;
        int classes = 1;
        for (int i = 1; i < m; i++) {
            if (t[sa[i]] != t[sa[i - 1]]) classes++;
            c[sa[i]] = classes - 1;
        }

        // ---- doubling: sort by 2k using the classes from k ------------------
        vector<int> cNew(m);
        for (int k = 0; (1 << k) < m; k++) {
            int shift = 1 << k;
            // Shift starting positions left by `shift`; sa is already sorted by
            // the SECOND half, so a stable sort on the first half finishes it.
            for (int i = 0; i < m; i++) {
                tmp[i] = sa[i] - shift;
                if (tmp[i] < 0) tmp[i] += m;
            }
            fill(cnt.begin(), cnt.begin() + classes + 1, 0);
            for (int i = 0; i < m; i++) cnt[c[tmp[i]]]++;
            for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
            for (int i = m - 1; i >= 0; i--) sa[--cnt[c[tmp[i]]]] = tmp[i];

            cNew[sa[0]] = 0;
            classes = 1;
            for (int i = 1; i < m; i++) {
                pair<int, int> cur(c[sa[i]],     c[(sa[i] + shift) % m]);
                pair<int, int> prv(c[sa[i - 1]], c[(sa[i - 1] + shift) % m]);
                if (cur != prv) classes++;
                cNew[sa[i]] = classes - 1;
            }
            c = cNew;
            if (classes == m) break;    // all suffixes already distinct
        }

        rnk = c;
        buildLCP(t);
    }

    // Kasai: walk suffixes in ORIGINAL order; the lcp can drop by at most 1
    // each step, so the total work is O(n).
    void buildLCP(const string &t) {
        int m = t.size();
        lcp.assign(m, 0);
        int k = 0;
        for (int i = 0; i < m; i++) {
            if (rnk[i] == 0) { k = 0; continue; }
            int j = sa[rnk[i] - 1];
            while (i + k < m && j + k < m && t[i + k] == t[j + k]) k++;
            lcp[rnk[i]] = k;
            if (k) k--;
        }
    }

    // Number of distinct non-empty substrings.
    // Every suffix contributes its length; adjacent suffixes double-count
    // exactly lcp[i] characters, so subtract those.
    long long distinctSubstrings() const {
        long long total = (long long)n * (n + 1) / 2;
        for (int i = 2; i <= n; i++) total -= lcp[i];
        return total;
    }

    // Longest substring that appears at least twice ("" if none).
    string longestRepeated() const {
        int best = 0, at = -1;
        for (int i = 1; i <= n; i++)
            if (lcp[i] > best) best = lcp[i], at = sa[i];
        return best ? s.substr(at, best) : string("");
    }

    // Range [lo, hi] of sa indices whose suffixes start with pat, or {-1,-1}.
    // Count of occurrences = hi - lo + 1.
    pair<int, int> occurrences(const string &pat) const {
        int m = pat.size();
        int first = -1;

        // lower bound: first sa index whose suffix is >= pat
        int a = 0, b = (int)sa.size() - 1;
        while (a <= b) {
            int mid = (a + b) / 2;
            if (s.compare(sa[mid], m, pat) >= 0) { first = mid; b = mid - 1; }
            else a = mid + 1;
        }
        if (first == -1 || s.compare(sa[first], m, pat) != 0) return make_pair(-1, -1);

        // upper bound: last sa index whose suffix still starts with pat
        int last = first;
        a = first; b = (int)sa.size() - 1;
        while (a <= b) {
            int mid = (a + b) / 2;
            if (s.compare(sa[mid], m, pat) == 0) { last = mid; a = mid + 1; }
            else b = mid - 1;
        }
        return make_pair(first, last);
    }
};

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string s = "banana";
    SuffixArray SA(s);

    cout << "s = " << s << "   (n = " << SA.n
         << ", arrays have " << SA.sa.size() << " entries incl. sentinel)\n\n";

    cout << " i | sa[i] | lcp[i] | suffix\n";
    cout << "---+-------+--------+----------------\n";
    for (size_t i = 0; i < SA.sa.size(); i++) {
        cout << ' ' << i << " |   " << SA.sa[i] << "   |   " << SA.lcp[i]
             << "    | " << (SA.sa[i] == SA.n ? string("$") : s.substr(SA.sa[i]) + "$")
             << "\n";
    }
    cout << "\n";

    // --- cross-check the order against a plain sort --------------------------
    vector<string> sufs;
    for (int i = 0; i < SA.n; i++) sufs.push_back(s.substr(i));
    sort(sufs.begin(), sufs.end());
    bool ok = true;
    for (int i = 0; i < SA.n; i++)
        if (sufs[i] != s.substr(SA.sa[i + 1])) ok = false;   // +1 skips sentinel
    cout << "sorted order matches std::sort : " << (ok ? "yes" : "NO") << "\n\n";

    // --- the classic applications -------------------------------------------
    cout << "distinctSubstrings() = " << SA.distinctSubstrings()
         << "  (expect 15)\n";
    cout << "longestRepeated()    = \"" << SA.longestRepeated()
         << "\"  (expect \"ana\")\n\n";

    // --- pattern occurrences -------------------------------------------------
    const char *pats[] = {"an", "na", "ban", "x"};
    for (int i = 0; i < 4; i++) {
        pair<int, int> r = SA.occurrences(pats[i]);
        cout << "occurrences of \"" << pats[i] << "\" : ";
        if (r.first == -1) cout << "none\n";
        else {
            cout << (r.second - r.first + 1) << "  at positions ";
            for (int j = r.first; j <= r.second; j++) cout << SA.sa[j] << ' ';
            cout << "\n";
        }
    }

    return 0;
}
