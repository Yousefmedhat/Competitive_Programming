/* =============================================================================
 * HASHING + SEGMENT TREE — substring hash of a string with POINT UPDATES
 * -----------------------------------------------------------------------------
 * USE WHEN
 *   The string CHANGES and you still need substring hashes:
 *     - "set s[i] = c, then ask: is s[l..r] a palindrome?"
 *     - "after each update, compare two substrings"
 *   This is CSES "Palindrome Queries", almost verbatim.
 *
 *   Static string -> "Hashing (substring).cpp" (O(1) queries, far cheaper).
 *   Push/pop at the ends only -> "Hashing.cpp".
 *   Insert/erase in the MIDDLE -> "Hashing Treap.cpp".
 *
 * COMPLEXITY : O(n) build, O(log n) per update, O(log n) per query.
 *
 * HOW IT WORKS (one line)
 *   Leaf i stores  c_i * base^i.  A node stores the SUM of its leaves. A range
 *   sum is therefore the hash of that range shifted by base^l — divide by
 *   base^l (multiply by the precomputed inverse) to normalize it.
 *
 * HOW TO USE
 *      init();                          // ONCE per program — fills pw/inv tables
 *      HashingSegmentTree A(n), B(n);   // forward and reverse
 *      for (int i = 1; i <= n; i++) {
 *          A.update(i, s[i-1]);
 *          B.update(n - i + 1, s[i-1]);
 *      }
 *      A.query(l, r);                   // hash of s[l..r]
 *      isPalindrome(A, B, l, r, n);
 *
 * GOTCHAS  — READ THIS ONE
 *   - *** THIS TEMPLATE IS 1-INDEXED. *** Every other file in this folder is
 *     0-indexed. query() divides by inv[l-1], so l must be >= 1; calling
 *     query(0, r) reads inv[-1] and silently returns garbage.
 *     Positions run 1..n. This is the bug you will actually hit.
 *   - You MUST call init() before constructing any tree.
 *   - N is fixed at 1e5+5. Raise it for bigger inputs (it also bounds the
 *     inverse table, so it must exceed n).
 *   - The reverse tree B stores position i at index n-i+1. Keep the two trees
 *     in sync on every update or palindrome checks go quietly wrong.
 *   - Characters map to (c - 'a' + 1); non-lowercase input needs a change.
 *
 * CSES : Palindrome Queries
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <utility>

using namespace std;

typedef long long ll;

const int N = 100005;
const ll mod1 = 1000000007LL, mod2 = 2000000011LL;
ll base1 = 131, base2 = 137;
ll pw1[N + 1], pw2[N + 1], inv1[N + 1], inv2[N + 1];

ll powmod(ll a, ll b, ll m) {
    ll ans = 1;
    a %= m;
    while (b > 0) {
        if (b & 1) ans = ans * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return ans;
}

// Call ONCE, before building any tree.
void init() {
    pw1[0] = pw2[0] = inv1[0] = inv2[0] = 1;
    ll t1 = powmod(base1, mod1 - 2, mod1);
    ll t2 = powmod(base2, mod2 - 2, mod2);
    for (int i = 1; i <= N; i++) {
        pw1[i] = base1 * pw1[i - 1] % mod1;
        pw2[i] = base2 * pw2[i - 1] % mod2;
        inv1[i] = inv1[i - 1] * t1 % mod1;
        inv2[i] = inv2[i - 1] * t2 % mod2;
    }
}

struct HashingSegmentTree {
private:
    vector<pair<ll, ll> > seg;
    int sz;

    pair<ll, ll> merge(pair<ll, ll> l, pair<ll, ll> r) {
        return make_pair((l.first + r.first) % mod1,
                         (l.second + r.second) % mod2);
    }

    void update(int l, int r, int node, int idx, ll ch) {
        if (l == r) {
            seg[node] = make_pair(ch * pw1[idx] % mod1, ch * pw2[idx] % mod2);
            return;
        }
        int mid = (l + r) >> 1;
        if (idx <= mid) update(l, mid, 2 * node + 1, idx, ch);
        else            update(mid + 1, r, 2 * node + 2, idx, ch);
        seg[node] = merge(seg[2 * node + 1], seg[2 * node + 2]);
    }

    pair<ll, ll> query(int l, int r, int node, int lx, int rx) {
        if (l >= lx && r <= rx) return seg[node];
        if (l > rx || r < lx) return make_pair(0LL, 0LL);
        int mid = (l + r) >> 1;
        return merge(query(l, mid, 2 * node + 1, lx, rx),
                     query(mid + 1, r, 2 * node + 2, lx, rx));
    }

public:
    HashingSegmentTree(int n) {
        sz = 1;
        while (sz <= n) sz *= 2;
        seg.assign(sz * 2, make_pair(0LL, 0LL));
    }

    // 1-INDEXED: idx in [1, n].
    void update(int idx, char ch) {
        update(0, sz - 1, 0, idx, (ll)(ch - 'a' + 1));
    }

    // 1-INDEXED, inclusive: 1 <= l <= r <= n.
    pair<ll, ll> query(int l, int r) {
        pair<ll, ll> ret = query(0, sz - 1, 0, l, r);
        ret.first  = ret.first  * inv1[l - 1] % mod1;
        ret.second = ret.second * inv2[l - 1] % mod2;
        return ret;
    }
};

// a = forward tree, b = reverse tree, both 1-indexed over a string of length n.
bool isPalindrome(HashingSegmentTree &a, HashingSegmentTree &b, int l, int r, int n) {
    return a.query(l, r) == b.query(n - r + 1, n - l + 1);
}

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    init();                                  // ONCE, before any tree

    string s = "abacaba";                    // 1-indexed positions 1..7
    int n = s.size();

    HashingSegmentTree A(n), B(n);
    for (int i = 1; i <= n; i++) {
        A.update(i, s[i - 1]);
        B.update(n - i + 1, s[i - 1]);       // reverse tree
    }

    cout << "s = " << s << "   (positions are 1-indexed here!)\n\n";

    // brute-force reference
    struct Helper {
        static bool brute(const string &t, int l, int r) {   // 1-indexed
            for (int a = l - 1, b = r - 1; a < b; a++, b--)
                if (t[a] != t[b]) return false;
            return true;
        }
    };

    cout << "palindrome queries on the original string:\n";
    int shown = 0;
    bool ok = true;
    for (int l = 1; l <= n; l++)
        for (int r = l; r <= n; r++) {
            bool got = isPalindrome(A, B, l, r, n);
            bool want = Helper::brute(s, l, r);
            if (got != want) ok = false;
            if (want && r - l + 1 >= 3 && shown < 4) {
                cout << "  [" << l << ".." << r << "] = \""
                     << s.substr(l - 1, r - l + 1) << "\" -> palindrome\n";
                shown++;
            }
        }
    cout << "  all " << n * (n + 1) / 2 << " ranges match brute force: "
         << (ok ? "yes" : "NO") << "\n\n";

    // --- now UPDATE the string and re-query ---------------------------------
    // change position 4 ('c') to 'b'  ->  "abababa"
    int pos = 4; char nc = 'b';
    A.update(pos, nc);
    B.update(n - pos + 1, nc);               // keep both trees in sync!
    s[pos - 1] = nc;

    cout << "after update: s[" << pos << "] = '" << nc << "'  ->  " << s << "\n";
    cout << "  [1..7] palindrome? " << (isPalindrome(A, B, 1, 7, n) ? "yes" : "no")
         << "   (abababa -> yes)\n";
    cout << "  [1..4] palindrome? " << (isPalindrome(A, B, 1, 4, n) ? "yes" : "no")
         << "   (abab    -> no)\n";
    cout << "  [2..6] palindrome? " << (isPalindrome(A, B, 2, 6, n) ? "yes" : "no")
         << "   (babab   -> yes)\n\n";

    bool ok2 = true;
    for (int l = 1; l <= n; l++)
        for (int r = l; r <= n; r++)
            if (isPalindrome(A, B, l, r, n) != Helper::brute(s, l, r)) ok2 = false;
    cout << "all ranges still match brute force after the update: "
         << (ok2 ? "yes" : "NO") << "\n";

    return 0;
}
