/* =============================================================================
 * ROLLING / DEQUE HASH — a hash of a string you keep MUTATING at both ends
 * -----------------------------------------------------------------------------
 * READ THIS FIRST
 *   For 95% of problems you want "Hashing (substring).cpp" instead — that one
 *   preprocesses a FIXED string once and answers any s[l..r] in O(1).
 *
 *   THIS file is for the other 5%: when the string itself is changing and you
 *   need its hash after every change. It maintains one hash for one CURRENT
 *   string, supporting push/pop at BOTH ends in O(1).
 *
 * USE WHEN
 *   - sliding window over a text, comparing each window against a pattern
 *   - a two-pointer / stack process that appends and removes characters
 *   - simulating a deque of characters and testing "is it a palindrome now?"
 *     (keep two of these: one fed forward, one fed reversed — see the demo)
 *   - incremental "does the current buffer equal X?" checks
 *
 * COMPLEXITY : O(1) per push/pop, O(n) construction of the power tables.
 *
 * HOW TO USE
 *      Hashing H(maxLen);          // maxLen = the most characters you'll hold
 *      H.push_back('a');
 *      H.push_front('b');
 *      H.pop_back(); H.pop_front();
 *      H.getHash();                // pair<int,int>, compare with another's
 *      H1 == H2                    // operator== compares hashes directly
 *      H.getString();              // the current contents (debug only)
 *
 * GOTCHAS
 *   - Two Hashing objects are only comparable if they were built with the SAME
 *     bases. The defaults match, so default-constructed ones are comparable.
 *   - Characters are mapped as (c - 'a' + 1), so this expects lowercase input.
 *     The +1 is what stops "a", "aa", "aaa" from all hashing to zero.
 *     Change mapChar() for other alphabets.
 *   - pop_back / pop_front on an empty object are no-ops, not errors.
 *   - Comparing hashes tells you the strings are equal WITH HIGH PROBABILITY.
 *     Double hashing over ~1e18 makes that safe in practice.
 *   - This costs a modular inverse multiply per pop_back. If you only ever push
 *     and never pop, the prefix-hash template is strictly faster.
 *
 * CSES : Palindrome Queries (alt), sliding-window matching problems
 * ============================================================================= */

#include <iostream>
#include <string>
#include <deque>
#include <utility>

using namespace std;

typedef long long ll;

struct Hashing {
private:
    static const ll mod1 = 1000000007LL;
    static const ll mod2 = 2000000011LL;   // both verified prime
    ll base1, base2, h1, h2, inv1, inv2, len;
    deque<ll> d;                            // stores MAPPED values, not raw chars
    ll *pw1, *pw2;

    static ll power(ll a, ll b, ll m) {
        ll ans = 1;
        a %= m;
        while (b > 0) {
            if (b & 1) ans = ans * a % m;
            a = a * a % m;
            b >>= 1;
        }
        return ans;
    }

    static ll mapChar(char c) { return (ll)(c - 'a' + 1); }

public:
    // sz = maximum number of characters this object will ever hold.
    Hashing(int sz = 1000006, ll x = 131, ll y = 137) {
        base1 = x; base2 = y;
        h1 = h2 = len = 0;
        inv1 = power(x, mod1 - 2, mod1);
        inv2 = power(y, mod2 - 2, mod2);
        pw1 = new ll[sz + 1];
        pw2 = new ll[sz + 1];
        pw1[0] = pw2[0] = 1;
        for (int i = 1; i <= sz; i++) {
            pw1[i] = pw1[i - 1] * x % mod1;
            pw2[i] = pw2[i - 1] * y % mod2;
        }
    }
    ~Hashing() { delete[] pw1; delete[] pw2; }

    // Non-copyable: the raw power arrays would be double-freed.
    Hashing(const Hashing &) = delete;
    Hashing &operator=(const Hashing &) = delete;

    void push_back(char c) {
        ll x = mapChar(c);
        h1 = (h1 * base1 + x) % mod1;
        h2 = (h2 * base2 + x) % mod2;
        len++;
        d.push_back(x);
    }

    void push_front(char c) {
        ll x = mapChar(c);
        h1 = (h1 + x * pw1[len]) % mod1;
        h2 = (h2 + x * pw2[len]) % mod2;
        len++;
        d.push_front(x);
    }

    void pop_back() {
        if (len == 0) return;
        ll x = d.back(); d.pop_back();
        h1 = ((h1 - x) % mod1 + mod1) % mod1;
        h1 = h1 * inv1 % mod1;
        h2 = ((h2 - x) % mod2 + mod2) % mod2;
        h2 = h2 * inv2 % mod2;
        len--;
    }

    void pop_front() {
        if (len == 0) return;
        ll x = d.front(); d.pop_front();
        len--;
        h1 = ((h1 - x * pw1[len]) % mod1 + mod1) % mod1;
        h2 = ((h2 - x * pw2[len]) % mod2 + mod2) % mod2;
    }

    void clear() { h1 = h2 = len = 0; d.clear(); }

    ll size() const { return len; }
    bool empty() const { return len == 0; }

    pair<int, int> getHash() const { return make_pair((int)h1, (int)h2); }

    bool operator==(const Hashing &o) const { return h1 == o.h1 && h2 == o.h2; }
    bool operator!=(const Hashing &o) const { return !(*this == o); }

    // Debug helper — O(len). Do not call inside a hot loop.
    string getString() const {
        string res;
        for (size_t i = 0; i < d.size(); i++) res += char(d[i] + 'a' - 1);
        return res;
    }
};

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    // --- basic push/pop at both ends -----------------------------------------
    Hashing H(100);
    string word = "bcd";
    for (size_t i = 0; i < word.size(); i++) H.push_back(word[i]);
    H.push_front('a');                       // now "abcd"
    cout << "after push_back(bcd) + push_front(a) : \"" << H.getString()
         << "\" (len " << H.size() << ")\n";

    Hashing G(100);
    string same = "abcd";
    for (size_t i = 0; i < same.size(); i++) G.push_back(same[i]);
    cout << "equals a freshly built \"abcd\" ? " << (H == G ? "yes" : "no") << "\n";

    H.pop_front(); H.pop_back();             // now "bc"
    cout << "after pop_front + pop_back           : \"" << H.getString() << "\"\n\n";

    // --- what this template is actually for: a sliding window ----------------
    // Find every occurrence of `pat` in `text` using an O(1)-update window.
    string text = "abracadabra", pat = "abra";
    Hashing target(100);
    for (size_t i = 0; i < pat.size(); i++) target.push_back(pat[i]);

    Hashing win(100);
    cout << "sliding-window search for \"" << pat << "\" in \"" << text << "\":\n  hits at ";
    for (size_t i = 0; i < text.size(); i++) {
        win.push_back(text[i]);
        if (win.size() > (ll)pat.size()) win.pop_front();
        if (win.size() == (ll)pat.size() && win == target)
            cout << (i - pat.size() + 1) << ' ';
    }
    cout << "  (expect 0 7)\n\n";

    // --- the deque trick: live palindrome checking ---------------------------
    // Keep the same characters in forward and reverse order; equal hashes
    // means the current buffer reads the same both ways.
    Hashing fwd(100), bwd(100);
    string feed = "abcba";
    cout << "live palindrome check while appending \"" << feed << "\":\n";
    for (size_t i = 0; i < feed.size(); i++) {
        fwd.push_back(feed[i]);
        bwd.push_front(feed[i]);             // same chars, reversed order
        cout << "  \"" << fwd.getString() << "\" -> "
             << (fwd == bwd ? "palindrome" : "not a palindrome") << "\n";
    }

    return 0;
}
