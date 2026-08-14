/* =============================================================================
 * Z-FUNCTION — longest match starting at each position
 * -----------------------------------------------------------------------------
 * THE ONE THING TO REMEMBER
 *   z[i] = length of the longest common prefix of s and s[i..].
 *          In words: "starting at i, how many characters agree with the start?"
 *   z[0] is defined as n here (some references leave it 0 — be consistent).
 *
 * USE WHEN
 *   - find all occurrences of a pattern             -> matchAll()
 *   - "how long does the prefix repeat starting here"
 *   - borders / periods (same as prefix function, different angle)
 *   - comparing a string against its own suffixes
 *
 *   Z vs PREFIX FUNCTION: interchangeable for most tasks. Z is the more natural
 *   fit when the question is "match STARTING at i"; the prefix function is the
 *   natural fit for borders, periods, and DP automata.
 *
 * COMPLEXITY : O(n) build, O(n + m) matching.
 *
 * THE IDENTITIES YOU WILL ACTUALLY USE
 *   MATCHING : run z on  pattern + '#' + text; a hit is z[i] == m.
 *   BORDER   : length k is a border of s  iff  z[n-k] == k.
 *   PERIOD   : p is a period of s  iff  p + z[p] == n  (or p == n).
 *
 * HOW TO USE
 *      vector<int> z = zFunction(s);
 *      vector<int> occ = matchAll(text, pat);   // 0-based start indices
 *      vector<int> b = bordersZ(s);             // ascending
 *      vector<int> p = periodsZ(s);             // ascending, includes n
 *
 * GOTCHAS
 *   - z[0] = n here. If you loop over z looking for matches, start at i = 1.
 *   - matchAll's separator is '#'. If '#' can appear in the input, change it to
 *     something outside the alphabet (e.g. '\1'). Silent WA otherwise.
 *   - 0-based everywhere.
 *
 * CSES : String Matching, Finding Borders, Finding Periods, String Functions
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// z[i] = LCP(s, s[i..]).  z[0] = n.
vector<int> zFunction(const string &s) {
    int n = s.size();
    vector<int> z(n, 0);
    if (n == 0) return z;
    z[0] = n;
    // [l, r) is the rightmost-reaching segment that matches a prefix of s.
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);   // mirror what we already know
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

// All 0-based start positions where pat occurs in text.
vector<int> matchAll(const string &text, const string &pat) {
    vector<int> occ;
    if (pat.empty() || pat.size() > text.size()) return occ;

    const char SEP = '#';                  // <-- must not appear in text or pat
    string combined = pat + SEP + text;
    vector<int> z = zFunction(combined);

    int m = pat.size();
    for (int i = m + 1; i < (int)combined.size(); i++)
        if (z[i] >= m) occ.push_back(i - m - 1);
    return occ;
}

// Border lengths of s, ascending, excluding n.  k is a border iff z[n-k] == k.
vector<int> bordersZ(const string &s) {
    int n = s.size();
    vector<int> z = zFunction(s), res;
    for (int k = 1; k < n; k++)
        if (z[n - k] == k) res.push_back(k);
    return res;
}

// Period lengths of s, ascending, including the trivial period n.
// p is a period iff p + z[p] == n.
vector<int> periodsZ(const string &s) {
    int n = s.size();
    vector<int> z = zFunction(s), res;
    for (int p = 1; p < n; p++)
        if (p + z[p] == n) res.push_back(p);
    res.push_back(n);
    return res;
}

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    // --- the z array itself --------------------------------------------------
    string s = "aabxaabxcaabxaabxay";
    vector<int> z = zFunction(s);
    cout << "s = " << s << "\nz = ";
    for (size_t i = 0; i < z.size(); i++) cout << z[i] << ' ';
    cout << "\n  (z[4]=4 -> \"aabx\" reappears at index 4)\n\n";

    // --- pattern matching ----------------------------------------------------
    string text = "abababa", pat = "aba";
    vector<int> occ = matchAll(text, pat);
    cout << "occurrences of \"" << pat << "\" in \"" << text << "\" : ";
    for (size_t i = 0; i < occ.size(); i++) cout << occ[i] << ' ';
    cout << "  (expect 0 2 4)\n\n";

    // --- borders and periods -------------------------------------------------
    string t = "abacaba";
    vector<int> b = bordersZ(t);
    cout << "borders of \"" << t << "\" : ";
    for (size_t i = 0; i < b.size(); i++) cout << b[i] << ' ';
    cout << "  (expect 1 3)\n";

    vector<int> p = periodsZ(t);
    cout << "periods of \"" << t << "\" : ";
    for (size_t i = 0; i < p.size(); i++) cout << p[i] << ' ';
    cout << "  (expect 4 6 7)\n\n";

    string u = "aaaa";
    vector<int> p2 = periodsZ(u);
    cout << "periods of \"" << u << "\" : ";
    for (size_t i = 0; i < p2.size(); i++) cout << p2[i] << ' ';
    cout << "  (expect 1 2 3 4)\n";

    return 0;
}
