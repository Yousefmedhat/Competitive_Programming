/* =============================================================================
 * PREFIX FUNCTION (KMP) — borders, periods, matching, and the KMP automaton
 * -----------------------------------------------------------------------------
 * THE ONE THING TO REMEMBER
 *   pi[i] = length of the longest proper prefix of s[0..i] that is also a
 *           suffix of s[0..i].  "Proper" means it cannot be the whole thing.
 *   Almost every KMP problem is a one-liner once you have pi[].
 *
 * USE WHEN
 *   - find all occurrences of a pattern in a text          -> matchAll()
 *   - list every BORDER of a string                        -> borders()
 *   - find the smallest PERIOD of a string                 -> smallestPeriod()
 *   - count occurrences of each prefix inside the string   -> prefixOccurrences()
 *   - DP over "how much of the pattern have I matched"     -> buildAutomaton()
 *
 *   KMP vs Z-FUNCTION: they solve the same problems. Use prefix function when
 *   you need borders/periods or a DP automaton; use Z when you want "longest
 *   match starting here". Knowing one well beats knowing both badly.
 *
 * COMPLEXITY : O(n) build, O(n + m) matching, O(m * A) for the automaton.
 *
 * THE IDENTITIES YOU WILL ACTUALLY USE
 *   BORDERS  : the borders of s are  pi[n-1], pi[pi[n-1]-1], ... down to 0.
 *   PERIOD   : the smallest period of s is  n - pi[n-1].
 *              s is a full repetition of that period iff n % (n - pi[n-1]) == 0.
 *   MATCHING : run pi on  pattern + '#' + text  and look for values == m.
 *              The separator MUST NOT appear in either string.
 *
 * HOW TO USE
 *      vector<int> pi = prefixFunction(s);
 *      vector<int> occ = matchAll(text, pat);   // 0-based start indices
 *      vector<int> b   = borders(s);            // ascending, excludes n
 *      int p = smallestPeriod(s);
 *      auto aut = buildAutomaton(pat);          // aut[state][c] -> new state
 *
 * GOTCHAS
 *   - pi[0] is always 0.
 *   - matchAll's separator is '#'. If '#' can appear in the input, change it to
 *     something outside the alphabet (e.g. '\1'). This is a silent WA otherwise.
 *   - buildAutomaton indexes chars as c - 'a' (26 letters). Change ALPHA/ord if
 *     the problem uses digits or uppercase.
 *   - Everything here is 0-based and returns 0-based indices.
 *
 * CSES : String Matching, Finding Borders, Finding Periods, Required Substring
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// pi[i] = longest proper prefix of s[0..i] that is also a suffix of s[0..i].
vector<int> prefixFunction(const string &s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        // Fall back through shorter and shorter borders until we can extend.
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// All 0-based start positions where pat occurs in text.
vector<int> matchAll(const string &text, const string &pat) {
    vector<int> occ;
    if (pat.empty() || pat.size() > text.size()) return occ;

    const char SEP = '#';                  // <-- must not appear in text or pat
    string combined = pat + SEP + text;
    vector<int> pi = prefixFunction(combined);

    int m = pat.size();
    for (int i = m + 1; i < (int)combined.size(); i++)
        if (pi[i] == m) occ.push_back(i - 2 * m);   // start index inside text
    return occ;
}

// Every border length of s, ascending, excluding the trivial border n.
// A border is a string that is both a proper prefix and a proper suffix.
vector<int> borders(const string &s) {
    vector<int> pi = prefixFunction(s), res;
    int k = s.empty() ? 0 : pi[s.size() - 1];
    while (k > 0) { res.push_back(k); k = pi[k - 1]; }
    reverse(res.begin(), res.end());
    return res;
}

// Smallest p such that s[i] == s[i+p] for all valid i.
// Note: this p does not have to divide n (e.g. "abcab" has period 3).
int smallestPeriod(const string &s) {
    int n = s.size();
    if (n == 0) return 0;
    vector<int> pi = prefixFunction(s);
    return n - pi[n - 1];
}

// All periods of s, ascending. (CSES "Finding Periods" wants exactly this.)
int smallestFullPeriod(const string &s) {   // smallest p that divides n, or n
    int n = s.size(), p = smallestPeriod(s);
    return (n % p == 0) ? p : n;
}

// cntPrefix[k] = how many times the prefix of length k occurs inside s.
// Classic trick: walk pi backwards accumulating counts, then add 1 per position.
vector<int> prefixOccurrences(const string &s) {
    int n = s.size();
    vector<int> pi = prefixFunction(s), cnt(n + 1, 0);
    for (int i = 0; i < n; i++) cnt[pi[i]]++;
    for (int i = n - 1; i > 0; i--) cnt[pi[i - 1]] += cnt[i];
    for (int i = 0; i <= n; i++) cnt[i]++;      // each prefix occurs as itself
    cnt[0] = 0;                                 // empty prefix: not counted
    return cnt;
}

// KMP AUTOMATON: aut[state][c] = new state after being in `state`
// (meaning: `state` characters of pat are matched) and reading character c.
// state ranges 0..m. Reaching state m means a full occurrence.
// This is what turns "avoid/contain a substring" into a clean DP.
static const int ALPHA = 26;
static inline int ordc(char c) { return c - 'a'; }

vector<vector<int> > buildAutomaton(const string &pat) {
    int m = pat.size();
    vector<int> pi = prefixFunction(pat);
    vector<vector<int> > aut(m + 1, vector<int>(ALPHA, 0));
    for (int state = 0; state <= m; state++) {
        for (int c = 0; c < ALPHA; c++) {
            if (state < m && c == ordc(pat[state])) {
                aut[state][c] = state + 1;          // extend the match
            } else {
                // Fall back to the longest border and retry there.
                aut[state][c] = (state == 0) ? 0 : aut[pi[state - 1]][c];
            }
        }
    }
    return aut;
}

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    // --- prefix function -----------------------------------------------------
    string s = "abacaba";
    vector<int> pi = prefixFunction(s);
    cout << "s  = " << s << "\npi = ";
    for (size_t i = 0; i < pi.size(); i++) cout << pi[i] << ' ';
    cout << "\n\n";

    // --- pattern matching ----------------------------------------------------
    string text = "abababa", pat = "aba";
    vector<int> occ = matchAll(text, pat);
    cout << "occurrences of \"" << pat << "\" in \"" << text << "\" : ";
    for (size_t i = 0; i < occ.size(); i++) cout << occ[i] << ' ';
    cout << "  (expect 0 2 4 — overlaps included)\n\n";

    // --- borders -------------------------------------------------------------
    vector<int> b = borders(s);
    cout << "borders of \"" << s << "\" : ";
    for (size_t i = 0; i < b.size(); i++) cout << b[i] << ' ';
    cout << "  (expect 1 3 -> \"a\", \"aba\")\n\n";

    // --- periods -------------------------------------------------------------
    cout << "smallestPeriod(\"abcabcabc\") = " << smallestPeriod("abcabcabc")
         << "  (expect 3)\n";
    cout << "smallestPeriod(\"abcab\")     = " << smallestPeriod("abcab")
         << "  (expect 3, does not divide 5)\n";
    cout << "smallestFullPeriod(\"abcab\") = " << smallestFullPeriod("abcab")
         << "  (expect 5)\n\n";

    // --- prefix occurrence counts -------------------------------------------
    vector<int> cnt = prefixOccurrences(s);
    cout << "prefix occurrence counts in \"" << s << "\":\n";
    for (int k = 1; k <= (int)s.size(); k++)
        cout << "  \"" << s.substr(0, k) << "\" occurs " << cnt[k] << " time(s)\n";
    cout << "\n";

    // --- KMP automaton, used for a real DP -----------------------------------
    // Count strings of length L over {a,b,c} that CONTAIN "abc" at least once.
    string needle = "abc";
    int L = 5, ALPHABET_USED = 3;
    vector<vector<int> > aut = buildAutomaton(needle);
    int m = needle.size();

    // dp[state] = number of ways to be in this matching state, having not yet
    // completed the pattern. Once we hit state m we move the count to `done`.
    vector<long long> dp(m + 1, 0);
    long long done = 0;
    dp[0] = 1;
    for (int step = 0; step < L; step++) {
        vector<long long> ndp(m + 1, 0);
        done *= ALPHABET_USED;                 // already-matched stay matched
        for (int st = 0; st < m; st++) {
            if (!dp[st]) continue;
            for (int c = 0; c < ALPHABET_USED; c++) {
                int to = aut[st][c];
                if (to == m) done += dp[st];
                else ndp[to] += dp[st];
            }
        }
        dp = ndp;
    }
    cout << "strings of length " << L << " over {a,b,c} containing \""
         << needle << "\" : " << done << "  (expect 27 of 3^5 = 243)\n";

    return 0;
}
