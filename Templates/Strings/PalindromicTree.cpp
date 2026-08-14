/* =============================================================================
 * PALINDROMIC TREE / EERTREE — one node per DISTINCT palindromic substring
 * -----------------------------------------------------------------------------
 * THE KEY FACT
 *   A string of length n has at most n DISTINCT palindromic substrings. The
 *   eertree stores exactly one node per distinct palindrome, so it is O(n).
 *   That is the thing Manacher cannot give you: Manacher counts palindromes by
 *   POSITION, the eertree groups them by IDENTITY.
 *
 * USE WHEN
 *   - "how many DISTINCT palindromic substrings?"        -> countDistinct()
 *   - "how many times does each palindrome occur?"        -> calcOccurrences()
 *   - "most frequent palindrome" / "longest palindrome"
 *   - "number of palindromes ending at each position"     -> depth via cnt[]
 *
 *   MANACHER vs EERTREE:
 *     Manacher -> total palindromic substrings counting positions, O(1) isPal.
 *     Eertree  -> distinct palindromes, per-palindrome occurrence counts.
 *   If the word "distinct" appears in the statement, you want this file.
 *
 * COMPLEXITY : O(n * A) build with array children (A = 26). Amortized O(n)
 *              suffix-link walking. n = 1e6 fine.
 *
 * STRUCTURE (two roots — this trips people up)
 *   Node 1 : the "imaginary" root with len = -1. Its link is itself.
 *   Node 2 : the empty-string root with len = 0. Its link is node 1.
 *   Real palindromes are nodes 3, 4, 5, ... — so loops over real palindromes
 *   start at index 3, not 0 or 1.
 *
 *   len[v]  : length of the palindrome at v.
 *   link[v] : longest proper palindromic SUFFIX of v that is also a palindrome.
 *   oc[v]   : occurrence count — only valid AFTER calcOccurrences().
 *   cnt[v]  : number of palindromic suffixes of v (a "series" count, useful for
 *             palindromic-factorization DP).
 *   st/en   : start/end index of the FIRST occurrence of this palindrome.
 *
 * HOW TO USE
 *      PalindromicTree pt(s);
 *      for (int i = 0; i < (int)s.size(); i++) pt.add(i);   // feed characters
 *      pt.countDistinct();          // # of distinct palindromic substrings
 *      pt.calcOccurrences();        // fill oc[]; call ONCE, after all add()
 *      pt.longest();                // longest palindromic substring
 *      pt.mostFrequent();           // {palindrome, occurrences}
 *
 * GOTCHAS
 *   - You must call add(i) for every i yourself; the constructor only sets up
 *     the two roots. (Kept that way so you can interleave per-step queries.)
 *   - calcOccurrences() must be called exactly once and only after all add()s.
 *     Calling it twice double-counts.
 *   - Alphabet is 'a'..'z'. Change ALPHA / ord() for anything else.
 *   - Real palindromes are nodes 3..sz. Node 1 and 2 are sentinels.
 *
 * CSES : All Palindromes (distinct variants), Counting Patterns (palindromic)
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

struct PalindromicTree {
    static const int ALPHA = 26;                 // <-- alphabet size
    static int ord(char c) { return c - 'a'; }   // <-- alphabet mapping

    struct Node {
        int nxt[ALPHA];
        int len, st, en, link, cnt;
        long long oc;
        Node() {
            fill(nxt, nxt + ALPHA, 0);
            len = st = en = link = cnt = 0;
            oc = 0;
        }
    };

    string s;
    vector<Node> t;
    int sz, last;

    PalindromicTree() : sz(0), last(0) {}
    PalindromicTree(const string &_s) { init(_s); }

    void init(const string &_s) {
        s = _s;
        t.assign(s.size() + 5, Node());
        sz = 2; last = 2;
        t[1].len = -1; t[1].link = 1;   // imaginary root
        t[2].len = 0;  t[2].link = 1;   // empty-string root
    }

    // Feed s[pos]. Returns true if a NEW distinct palindrome was created.
    bool add(int pos) {
        int cur = last, curlen = 0;
        int ch = ord(s[pos]);

        // Walk suffix links until we find a palindrome we can wrap s[pos] around.
        while (true) {
            curlen = t[cur].len;
            if (pos - 1 - curlen >= 0 && s[pos - 1 - curlen] == s[pos]) break;
            cur = t[cur].link;
        }

        if (t[cur].nxt[ch]) {           // this palindrome already exists
            last = t[cur].nxt[ch];
            t[last].oc++;
            return false;
        }

        sz++;
        last = sz;
        t[sz].oc = 1;
        t[sz].len = t[cur].len + 2;
        t[cur].nxt[ch] = sz;
        t[sz].en = pos;
        t[sz].st = pos - t[sz].len + 1;

        if (t[sz].len == 1) {           // single character: link to empty root
            t[sz].link = 2;
            t[sz].cnt = 1;
            return true;
        }

        // Find the longest proper palindromic suffix of the new palindrome.
        while (true) {
            cur = t[cur].link;
            curlen = t[cur].len;
            if (pos - 1 - curlen >= 0 && s[pos - 1 - curlen] == s[pos]) {
                t[sz].link = t[cur].nxt[ch];
                break;
            }
        }
        t[sz].cnt = 1 + t[t[sz].link].cnt;
        return true;
    }

    void addAll() { for (int i = 0; i < (int)s.size(); i++) add(i); }

    // Push occurrence counts down the suffix-link tree. Nodes were created in
    // increasing index order and a link always points to a SHORTER palindrome
    // (hence a smaller index), so a reverse index sweep is a valid topo order.
    void calcOccurrences() {
        for (int i = sz; i >= 3; i--) t[t[i].link].oc += t[i].oc;
    }

    // Number of DISTINCT palindromic substrings (excludes the two roots).
    int countDistinct() const { return sz - 2; }

    string palindromeAt(int v) const { return s.substr(t[v].st, t[v].len); }

    string longest() const {
        int best = 0, at = -1;
        for (int i = 3; i <= sz; i++)
            if (t[i].len > best) best = t[i].len, at = i;
        return at == -1 ? string("") : palindromeAt(at);
    }

    // Requires calcOccurrences() first.
    pair<string, long long> mostFrequent() const {
        long long best = 0; int at = -1;
        for (int i = 3; i <= sz; i++)
            if (t[i].oc > best) best = t[i].oc, at = i;
        return at == -1 ? make_pair(string(""), 0LL)
                        : make_pair(palindromeAt(at), best);
    }

    // Total palindromic substrings counting positions (matches Manacher's count).
    // Requires calcOccurrences() first.
    long long totalOccurrences() const {
        long long total = 0;
        for (int i = 3; i <= sz; i++) total += t[i].oc;
        return total;
    }
};

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string s = "abacaba";
    PalindromicTree pt(s);
    pt.addAll();                 // feed every character
    pt.calcOccurrences();        // exactly once, after all add()s

    cout << "s = " << s << "\n\n";

    cout << "distinct palindromic substrings : " << pt.countDistinct() << "\n";
    cout << "  they are: ";
    for (int i = 3; i <= pt.sz; i++) cout << pt.palindromeAt(i) << ' ';
    cout << "\n  (expect 7: a b aba c aca bacab abacaba)\n\n";

    cout << "longest palindrome      : " << pt.longest() << "\n";
    pair<string, long long> mf = pt.mostFrequent();
    cout << "most frequent palindrome: \"" << mf.first << "\" x " << mf.second << "\n";
    cout << "total occurrences (should match Manacher's count) : "
         << pt.totalOccurrences() << "\n\n";

    // --- per-palindrome occurrence table -------------------------------------
    cout << "palindrome | occurrences\n";
    cout << "-----------+------------\n";
    for (int i = 3; i <= pt.sz; i++)
        cout << "  " << pt.palindromeAt(i) << string(max(0, 9 - pt.t[i].len), ' ')
             << "|  " << pt.t[i].oc << "\n";
    cout << "\n";

    // --- cross-check distinct count against brute force ----------------------
    string t2 = "aabaacaabaa";
    PalindromicTree pt2(t2);
    pt2.addAll();
    pt2.calcOccurrences();

    vector<string> uniq;
    for (int l = 0; l < (int)t2.size(); l++)
        for (int r = l; r < (int)t2.size(); r++) {
            string sub = t2.substr(l, r - l + 1);
            string rev(sub.rbegin(), sub.rend());
            if (sub == rev) uniq.push_back(sub);
        }
    long long bruteTotal = uniq.size();
    sort(uniq.begin(), uniq.end());
    uniq.erase(unique(uniq.begin(), uniq.end()), uniq.end());

    cout << "cross-check on \"" << t2 << "\":\n";
    cout << "  distinct : eertree=" << pt2.countDistinct()
         << "  brute=" << uniq.size()
         << (pt2.countDistinct() == (int)uniq.size() ? "  OK" : "  MISMATCH") << "\n";
    cout << "  total    : eertree=" << pt2.totalOccurrences()
         << "  brute=" << bruteTotal
         << (pt2.totalOccurrences() == bruteTotal ? "  OK" : "  MISMATCH") << "\n";

    return 0;
}
