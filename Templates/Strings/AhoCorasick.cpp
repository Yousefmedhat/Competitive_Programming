/* =============================================================================
 * AHO-CORASICK — match MANY patterns against ONE text in a single pass
 * -----------------------------------------------------------------------------
 * THE ONE THING TO REMEMBER
 *   It is a TRIE of all patterns + FAILURE LINKS (exactly KMP's fallback idea,
 *   generalized to a whole dictionary). Feed the text through it once; every
 *   pattern occurrence is found on the way.
 *
 * USE WHEN
 *   - "given k patterns, count occurrences of each in the text"
 *   - "does the text contain any forbidden word?"
 *   - DP over "the longest pattern-prefix I currently match" (spam-filter DP,
 *     "build a string avoiding all forbidden words", etc.)
 *
 *   ONE pattern only -> use KMP, it is shorter.
 *   Substring queries against one fixed text -> use a SUFFIX AUTOMATON.
 *   Many patterns at once -> this file.
 *
 * COMPLEXITY : O(sum of pattern lengths * A) to build, O(|text|) to run,
 *              plus O(nodes) to propagate. A = alphabet = 26.
 *
 * THE THREE STEPS (in this order, always)
 *   1. insert() every pattern, saving the returned node index per pattern
 *   2. build()              <- failure + output links; AFTER all inserts
 *   3. search(text), then propagate(cnt)
 *   Then cnt[patternNode[i]] is the number of occurrences of pattern i.
 *
 * GOTCHAS
 *   - build() must come after ALL inserts. Inserting afterwards silently
 *     corrupts the automaton.
 *   - Alphabet is 'a'..'z' (26). Change the loops and `c - 'a'` for others.
 *   - DUPLICATE patterns share a node — that's why isEnd is a COUNT, not a
 *     bool. Keep the per-pattern node index from insert() and you are fine.
 *   - propagate() must use BFS order, not raw node index order. The long
 *     comment on propagate() below explains why; do not "simplify" it.
 *   - Occurrence counts can exceed int for large texts; switch cnt to long long.
 *
 * CSES : Finding Patterns, Counting Patterns, Word Combinations (alt)
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <math.h>
#include <algorithm>
#include <deque>
#include <queue>
using namespace std;
#define ll long long
#define endl "\n"

struct AhoCorasick {
    struct Node {
        int child[26];  // child[c] = index of child node for character c, -1 if none
        int fail;       // failure link: longest proper suffix of this node's string that is also a prefix of some pattern
        int out;        // output link: nearest fail-ancestor that is a complete pattern end (for chained matches)
        int isEnd;      // how many patterns end at this node (>1 if duplicate patterns)
        Node() {
            fill(child, child + 26, -1);
            fail = out = isEnd = 0;
        }
    };

    vector<Node> t;
    vector<int> order; // BFS traversal order of nodes — used for correct bottom-up propagation

    AhoCorasick() {
        t.push_back(Node()); // node 0 is the root (empty string)
    }

    // Inserts a pattern into the trie.
    // Returns the index of the node where the pattern ends (used later to query its count).
    int insert(string& s) {
        int cur = 0;
        for (auto c : s) {
            int idx = c - 'a';
            if (t[cur].child[idx] == -1) {
                t[cur].child[idx] = t.size(); // create new node
                t.push_back(Node());
            }
            cur = t[cur].child[idx];
        }
        t[cur].isEnd++;
        return cur;
    }

    // Builds failure links and output links using BFS (must be called after all inserts).
    // Failure links let us fall back to the longest matching suffix when a character doesn't match.
    // This transforms the trie into an automaton that can process text in O(|text|).
    void build() {
        queue<int> q;

        // Root's direct children: their fail link points to root.
        // Missing root children are redirected to root itself (so we never get stuck).
        for (int c = 0; c < 26; c++) {
            if (t[0].child[c] == -1)
                t[0].child[c] = 0; // missing edge from root loops back to root
            else {
                t[t[0].child[c]].fail = 0;
                q.push(t[0].child[c]);
                order.push_back(t[0].child[c]); // record BFS order
            }
        }

        while (!q.empty()) {
            int v = q.front(); q.pop();

            // Output link: if our fail node is a pattern end, point there;
            // otherwise inherit its output link (chains through all matching suffixes).
            t[v].out = t[t[v].fail].isEnd ? t[v].fail : t[t[v].fail].out;

            for (int c = 0; c < 26; c++) {
                if (t[v].child[c] == -1)
                    // No edge for c: follow the fail link's transition instead (automaton shortcut).
                    t[v].child[c] = t[t[v].fail].child[c];
                else {
                    // Edge exists: child's fail = where we'd end up if we followed fail and then took c.
                    t[t[v].child[c]].fail = t[t[v].fail].child[c];
                    q.push(t[v].child[c]);
                    order.push_back(t[v].child[c]); // record BFS order
                }
            }
        }
    }

    // Runs the automaton over text, counting how many times the automaton visits each node.
    // cnt[v] = number of times text passes through node v (i.e., the suffix ending here matched node v's string).
    vector<int> search(string& text) {
        vector<int> cnt(t.size(), 0);
        int cur = 0;
        for (auto c : text) {
            cur = t[cur].child[c - 'a'];
            cnt[cur]++;
        }
        return cnt;
    }

    // Propagates counts up the fail tree so that each node accumulates
    // occurrences from all nodes whose fail link (directly or transitively) points to it.
    // After this, cnt[v] = total occurrences of the pattern ending at v in the text.
    //
    // WHY BFS ORDER and not raw index order:
    // Fail links don't respect node index order — a node with a higher index can be the
    // fail target of a node with a lower index (depending on insertion order).
    // BFS order guarantees children are always processed before their fail-link parents,
    // so when we propagate cnt[v] -> cnt[fail[v]], fail[v] hasn't been processed yet.
    void propagate(vector<int>& cnt) {
        for (int i = (int)order.size() - 1; i >= 0; i--)
            cnt[t[order[i]].fail] += cnt[order[i]];
    }
};

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */

// Slow reference, used here only to prove the automaton is right.
int bruteCount(const string &text, const string &pat) {
    int c = 0;
    for (size_t i = 0; i + pat.size() <= text.size(); i++)
        if (text.compare(i, pat.size(), pat) == 0) c++;
    return c;
}

signed main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);

    string text = "abababcabc";
    vector<string> patterns;
    patterns.push_back("ab");       // overlapping, frequent
    patterns.push_back("abc");      // suffix-linked to "bc"
    patterns.push_back("bc");
    patterns.push_back("ababc");
    patterns.push_back("xyz");      // absent
    patterns.push_back("ab");       // DUPLICATE — shares a node with patterns[0]

    int k = patterns.size();

    // --- step 1: insert every pattern, keeping its end node -------------------
    AhoCorasick ac;
    vector<int> patternNode(k);
    for (int i = 0; i < k; i++)
        patternNode[i] = ac.insert(patterns[i]);

    // --- step 2: build failure + output links (AFTER all inserts) ------------
    ac.build();

    // --- step 3: run the text through, then propagate counts up fail links ---
    vector<int> cnt = ac.search(text);
    ac.propagate(cnt);

    cout << "text = " << text << "\n\n";
    cout << "pattern | count | brute | ok\n";
    cout << "--------+-------+-------+----\n";
    bool allOk = true;
    for (int i = 0; i < k; i++) {
        int got = cnt[patternNode[i]];
        int want = bruteCount(text, patterns[i]);
        if (got != want) allOk = false;
        cout << "  " << patterns[i] << string(max(0, 6 - (int)patterns[i].size()), ' ')
             << "|   " << got << "   |   " << want << "   | "
             << (got == want ? "OK" : "BAD") << "\n";
    }
    cout << "\nall counts match brute force: " << (allOk ? "yes" : "NO") << "\n";
    cout << "note: the two \"ab\" entries share one trie node, which is why\n"
         << "      isEnd is a counter and we keep a node index per pattern.\n";

    return 0;
}