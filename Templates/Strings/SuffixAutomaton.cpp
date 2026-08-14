/* =============================================================================
 * SUFFIX AUTOMATON (SAM) — the swiss army knife of substring problems
 * -----------------------------------------------------------------------------
 * WHAT IT IS (the one-line mental model you need in contest)
 *   A DAG with <= 2n states. Every path from the start state spells a DISTINCT
 *   substring of s, and every distinct substring is spelled by exactly one path.
 *   So "count substrings with property X" becomes "walk the DAG".
 *
 * USE WHEN
 *   - count DISTINCT substrings
 *   - count OCCURRENCES of a pattern (build SAM of the TEXT, then walk pattern)
 *   - k-th lexicographically smallest substring
 *   - longest common substring of 2 strings
 *   - first occurrence position of a pattern
 *
 *   SAM vs SUFFIX ARRAY — how to pick:
 *     SAM  is better for counting / automaton-walking / online-append problems.
 *     SA   is better for anything needing SORTED suffix ORDER or LCP intervals.
 *   If you can do it with SAM, SAM is usually shorter and faster to write.
 *
 * COMPLEXITY : O(n * A) build (A = alphabet = 26 here). Memory O(n * A).
 *              n up to ~1e6 is fine.
 *
 * KEY FIELDS (what every state means)
 *   len[v]   : length of the LONGEST string in state v's equivalence class.
 *   link[v]  : suffix link -> the state holding the longest proper suffix that
 *              lives in a DIFFERENT class. The links form a TREE rooted at 0.
 *   minlen(v) = len[link[v]] + 1. State v represents ALL substrings whose lengths
 *              lie in [minlen(v), len[v]] and which share the same end-position set.
 *   cnt[v]   : number of occurrences (call countOccurrences() first).
 *   firstPos[v]: END index of the first occurrence of state v's longest string.
 *
 * HOW TO USE
 *      SuffixAutomaton sam(s);
 *      sam.distinctSubstrings();        // # of distinct non-empty substrings
 *      sam.countOccurrences();          // fills cnt[]; call BEFORE occurrencesOf
 *      sam.occurrencesOf(pat);          // how many times pat occurs in s
 *      sam.contains(pat);               // is pat a substring of s?
 *      sam.firstOccurrence(pat);        // 0-based start index, or -1
 *      sam.kthSubstring(k);             // k-th smallest DISTINCT substring (1-based)
 *      SuffixAutomaton::longestCommonSubstring(a, b);
 *
 * GOTCHAS
 *   - ALPHABET is hardcoded to 'a'..'z' (see A and ord()). Change BOTH if the
 *     problem uses digits or uppercase. Forgetting this is the #1 SAM bug.
 *   - Call countOccurrences() exactly once, after the SAM is fully built.
 *     Calling it twice double-counts.
 *   - CLONED states must get cnt = 0, not 1 — handled below via isClone. If you
 *     ever rewrite SAM from memory, that is the bug you will hit.
 *   - distinctSubstrings() returns long long; n = 1e5 already overflows int.
 *
 * CSES : Distinct Substrings, Counting Patterns, Finding Patterns,
 *        Substring Order I / II, Substring Distribution
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct SuffixAutomaton {
    static const int A = 26;                   // <-- alphabet size
    static int ord(char c) { return c - 'a'; } // <-- alphabet mapping

    struct State {
        int len, link;
        int next[A];
        bool isClone;
        int firstPos;
        State() {
            len = 0; link = -1; isClone = false; firstPos = -1;
            fill(next, next + A, -1);
        }
    };

    vector<State> st;
    vector<long long> cnt;   // occurrences   (countOccurrences)
    vector<long long> paths; // # substrings reachable from a state (kthSubstring)
    int last;

    SuffixAutomaton() { init(1); }
    SuffixAutomaton(const string &s) {
        init(s.size());
        for (char c : s) extend(c);
    }

    void init(int n) {
        st.clear();
        st.reserve(2 * n + 5);
        st.push_back(State());   // state 0 = root = empty string
        last = 0;
    }

    // Append one character. This is what makes SAM "online" — you can keep
    // feeding characters and the automaton stays correct at every step.
    void extend(char ch) {
        int c = ord(ch);
        int cur = st.size();
        st.push_back(State());
        st[cur].len = st[last].len + 1;
        st[cur].firstPos = st[cur].len - 1;

        int p = last;
        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;                  // fell off the root
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;              // q is already exactly what we need
            } else {
                // SPLIT: q represents strings of several lengths, but we only
                // want the short ones. Clone q, keep the short half, repoint.
                int clone = st.size();
                st.push_back(st[q]);           // copies next[] and link
                st[clone].len = st[p].len + 1;
                st[clone].isClone = true;
                st[clone].firstPos = st[q].firstPos;

                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    int size() const { return st.size(); }

    // States sorted by len ascending — a valid topological order of the suffix
    // link tree (a link always points to a strictly shorter state), so walking
    // it BACKWARDS pushes children into parents safely.
    vector<int> orderByLen() const {
        int n = st.size(), maxLen = 0;
        for (size_t i = 0; i < st.size(); i++) maxLen = max(maxLen, st[i].len);
        vector<int> bucket(maxLen + 2, 0), order(n);
        for (size_t i = 0; i < st.size(); i++) bucket[st[i].len]++;
        for (int i = 1; i <= maxLen; i++) bucket[i] += bucket[i - 1];
        for (int v = n - 1; v >= 0; v--) order[--bucket[st[v].len]] = v;
        return order;
    }

    // cnt[v] = occurrences in s of any string represented by state v.
    // Seed: every NON-clone state was created by extend() for one prefix, so it
    // ends at exactly one position -> cnt = 1. Clones get 0. Then push up links.
    void countOccurrences() {
        cnt.assign(st.size(), 0);
        for (int v = 1; v < (int)st.size(); v++)
            if (!st[v].isClone) cnt[v] = 1;

        vector<int> order = orderByLen();
        for (int i = (int)order.size() - 1; i >= 1; i--) {
            int v = order[i];
            if (st[v].link >= 0) cnt[st[v].link] += cnt[v];
        }
        cnt[0] = 0;
    }

    // Walk the pattern through the automaton. Returns the state, or -1 if the
    // pattern is not a substring at all.
    int walk(const string &pat) const {
        int cur = 0;
        for (size_t i = 0; i < pat.size(); i++) {
            int c = ord(pat[i]);
            if (st[cur].next[c] == -1) return -1;
            cur = st[cur].next[c];
        }
        return cur;
    }

    bool contains(const string &pat) const { return walk(pat) != -1; }

    // Requires countOccurrences() first.
    long long occurrencesOf(const string &pat) const {
        int v = walk(pat);
        return v == -1 ? 0 : cnt[v];
    }

    // 0-based start index of the first occurrence, or -1.
    int firstOccurrence(const string &pat) const {
        int v = walk(pat);
        return v == -1 ? -1 : st[v].firstPos - (int)pat.size() + 1;
    }

    // Number of distinct non-empty substrings.
    // Each state v contributes (len[v] - len[link[v]]) distinct strings.
    long long distinctSubstrings() const {
        long long total = 0;
        for (int v = 1; v < (int)st.size(); v++)
            total += st[v].len - st[st[v].link].len;
        return total;
    }

    // paths[v] = number of distinct substrings spelled by paths STARTING at v
    // (not counting the empty path). Needed for kthSubstring.
    void buildPaths() {
        paths.assign(st.size(), 0);
        vector<int> order = orderByLen();
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int v = order[i];
            paths[v] = 1;                       // the path ending here
            for (int c = 0; c < A; c++)
                if (st[v].next[c] != -1) paths[v] += paths[st[v].next[c]];
        }
        paths[0] -= 1;                          // root's own empty path doesn't count
    }

    // k-th lexicographically smallest DISTINCT substring, k is 1-based.
    // Returns "" if k is out of range. Call buildPaths() first.
    string kthSubstring(long long k) {
        if (paths.empty()) buildPaths();
        if (k > paths[0]) return "";
        string res;
        int v = 0;
        while (k > 0) {
            for (int c = 0; c < A; c++) {
                int to = st[v].next[c];
                if (to == -1) continue;
                if (k > paths[to]) { k -= paths[to]; continue; }
                res += char('a' + c);
                k--;                            // we just "used" the substring res
                v = to;
                break;
            }
        }
        return res;
    }

    // Longest common substring of a and b. Build SAM of a, then stream b
    // through it, falling back along suffix links whenever we get stuck.
    static string longestCommonSubstring(const string &a, const string &b) {
        SuffixAutomaton sam(a);
        int v = 0, l = 0, best = 0, bestEnd = 0;
        for (int i = 0; i < (int)b.size(); i++) {
            int c = ord(b[i]);
            while (v && sam.st[v].next[c] == -1) {
                v = sam.st[v].link;
                l = sam.st[v].len;             // we can only keep this many chars
            }
            if (sam.st[v].next[c] != -1) {
                v = sam.st[v].next[c];
                l++;
            }
            if (l > best) best = l, bestEnd = i;
        }
        return best ? b.substr(bestEnd - best + 1, best) : string("");
    }
};

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string s = "abcbc";
    SuffixAutomaton sam(s);

    cout << "s = " << s << "   (states: " << sam.size() << ")\n\n";

    // --- distinct substrings -------------------------------------------------
    // a ab abc abcb abcbc b bc bcb bcbc c cb cbc  ->  12
    cout << "distinct substrings : " << sam.distinctSubstrings() << "\n\n";

    // --- occurrence counting -------------------------------------------------
    sam.countOccurrences();                 // MUST come before occurrencesOf
    cout << "occurrences of \"bc\"  : " << sam.occurrencesOf("bc")  << "  (expect 2)\n";
    cout << "occurrences of \"b\"   : " << sam.occurrencesOf("b")   << "  (expect 2)\n";
    cout << "occurrences of \"abc\" : " << sam.occurrencesOf("abc") << "  (expect 1)\n";
    cout << "occurrences of \"xyz\" : " << sam.occurrencesOf("xyz") << "  (expect 0)\n\n";

    // --- membership and position --------------------------------------------
    cout << "contains(\"cbc\")        : " << (sam.contains("cbc") ? "yes" : "no") << "\n";
    cout << "contains(\"acb\")        : " << (sam.contains("acb") ? "yes" : "no") << "\n";
    cout << "firstOccurrence(\"bc\")  : " << sam.firstOccurrence("bc") << "  (expect 1)\n";
    cout << "firstOccurrence(\"cbc\") : " << sam.firstOccurrence("cbc") << "  (expect 2)\n\n";

    // --- k-th smallest distinct substring ------------------------------------
    cout << "sorted distinct substrings via kthSubstring:\n  ";
    for (long long k = 1; k <= sam.distinctSubstrings(); k++)
        cout << sam.kthSubstring(k) << ' ';
    cout << "\n\n";

    // --- longest common substring of two strings -----------------------------
    string a = "abcdxyz", b = "xyzabcd";
    cout << "LCS(\"" << a << "\", \"" << b << "\") = "
         << SuffixAutomaton::longestCommonSubstring(a, b) << "  (expect abcd)\n";

    return 0;
}
