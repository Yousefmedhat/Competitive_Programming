/* =============================================================================
 * TRIE (prefix tree) — prefix queries over a set of strings
 * -----------------------------------------------------------------------------
 * USE WHEN
 *   - "how many stored words start with this prefix?"
 *   - "is this exact word in the dictionary?"
 *   - DP over a dictionary: "split the text into dictionary words" (walk the
 *     trie from each position)                       -> see the demo below
 *   - autocomplete / longest matching prefix
 *
 *   If you need to match MANY patterns against ONE text simultaneously, you
 *   want AHO-CORASICK (a trie plus failure links), not a bare trie.
 *   If you need substring (not prefix) queries, you want a SUFFIX AUTOMATON.
 *
 * COMPLEXITY : insert / search / countPrefix all O(|word|).
 *              Memory O(total characters * ALPHA) — with ALPHA = 26 and 1e6
 *              total characters that is ~100 MB as int, so watch the limit.
 *
 * IMPLEMENTATION NOTE
 *   This uses a flat vector<Node> with integer indices instead of raw `new`
 *   pointers. It is faster, has no leaks, and (importantly) can be cleared and
 *   reused between test cases with clear().
 *
 * HOW TO USE
 *      Trie T;
 *      T.insert("apple");
 *      T.countWord("apple");     // how many times that exact word was inserted
 *      T.contains("apple");      // bool
 *      T.countPrefix("app");     // how many inserted words start with "app"
 *      T.walk(node, 'x');        // step one char; -1 if no edge (for DP)
 *
 * GOTCHAS
 *   - ALPHA / ord() are set to lowercase 'a'..'z'. Change BOTH for other
 *     alphabets. For bitwise-XOR tries (a very common trick) set ALPHA = 2 and
 *     feed bits from the high end instead of characters.
 *   - countPrefix("") returns 0 here, not the total word count. Root's prefix
 *     counter is never incremented.
 *   - Node 0 is the root and always exists.
 *
 * CSES : Word Combinations
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Trie {
    static const int ALPHA = 26;                 // <-- alphabet size
    static int ord(char c) { return c - 'a'; }   // <-- alphabet mapping

    struct Node {
        int child[ALPHA];
        int isEnd;    // how many words end exactly here (>1 means duplicates)
        int prefix;   // how many words pass through here
        Node() {
            fill(child, child + ALPHA, -1);
            isEnd = prefix = 0;
        }
    };

    vector<Node> t;

    Trie() { clear(); }

    void clear() {
        t.clear();
        t.push_back(Node());   // node 0 = root = empty prefix
    }

    void insert(const string &s) {
        int cur = 0;
        for (size_t i = 0; i < s.size(); i++) {
            int c = ord(s[i]);
            if (t[cur].child[c] == -1) {
                t[cur].child[c] = t.size();
                t.push_back(Node());
            }
            cur = t[cur].child[c];
            t[cur].prefix++;
        }
        t[cur].isEnd++;
    }

    // Follow the whole string; returns the node index, or -1 if the path dies.
    int find(const string &s) const {
        int cur = 0;
        for (size_t i = 0; i < s.size(); i++) {
            int c = ord(s[i]);
            if (t[cur].child[c] == -1) return -1;
            cur = t[cur].child[c];
        }
        return cur;
    }

    // Step a single character from a node. -1 if there is no such edge.
    // This is the primitive you want when doing DP over the trie.
    int walk(int node, char ch) const {
        if (node < 0) return -1;
        return t[node].child[ord(ch)];
    }

    bool isWord(int node) const { return node >= 0 && t[node].isEnd > 0; }

    int countWord(const string &s) const {
        int v = find(s);
        return v == -1 ? 0 : t[v].isEnd;
    }

    bool contains(const string &s) const { return countWord(s) > 0; }

    int countPrefix(const string &s) const {
        int v = find(s);
        return v == -1 ? 0 : t[v].prefix;
    }

    int size() const { return t.size(); }
};

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    Trie T;
    const char *words[] = {"apple", "app", "apricot", "banana", "app"};
    for (int i = 0; i < 5; i++) T.insert(words[i]);

    cout << "inserted: apple, app, apricot, banana, app   ("
         << T.size() << " nodes)\n\n";

    cout << "contains(\"app\")      : " << (T.contains("app") ? "yes" : "no") << "\n";
    cout << "contains(\"ap\")       : " << (T.contains("ap") ? "yes" : "no")
         << "   (a prefix is not a word)\n";
    cout << "countWord(\"app\")     : " << T.countWord("app")
         << "   (inserted twice)\n";
    cout << "countPrefix(\"ap\")    : " << T.countPrefix("ap")
         << "   (apple, app, apricot, app)\n";
    cout << "countPrefix(\"ban\")   : " << T.countPrefix("ban") << "\n";
    cout << "countPrefix(\"zzz\")   : " << T.countPrefix("zzz") << "\n\n";

    // --- the real use case: CSES "Word Combinations" -------------------------
    // In how many ways can `text` be built by concatenating dictionary words?
    // dp[i] = ways to build text[0..i-1]. From each i, walk the trie forward.
    string text = "ababc";
    Trie D;
    const char *dict[] = {"ab", "abab", "c", "abc", "b", "a"};
    for (int i = 0; i < 6; i++) D.insert(dict[i]);

    const long long MOD = 1000000007LL;
    int n = text.size();
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 0; i < n; i++) {
        if (!dp[i]) continue;
        int node = 0;
        for (int j = i; j < n; j++) {
            node = D.walk(node, text[j]);
            if (node == -1) break;                  // no dictionary word continues
            if (D.isWord(node)) dp[j + 1] = (dp[j + 1] + dp[i]) % MOD;
        }
    }
    cout << "ways to build \"" << text << "\" from {ab, abab, c, abc, b, a} = "
         << dp[n] << "\n";
    cout << "  expect 7:  a|b|a|b|c   a|b|ab|c   a|b|abc   ab|a|b|c\n"
         << "             ab|ab|c    ab|abc     abab|c\n";

    return 0;
}
