/* =============================================================================
 * SUBSTRING HASHING — O(1) hash of any s[l..r], double-modded and anti-hack
 * -----------------------------------------------------------------------------
 * THE ONE THING TO REMEMBER
 *   Build once in O(n), then compare ANY two substrings in O(1).
 *   This is the duct tape of string problems: when you don't know the "proper"
 *   algorithm, hashing plus binary search almost always gets you there.
 *
 * USE WHEN
 *   - compare two substrings for equality in O(1)
 *   - palindrome checks (hash the string and its reverse)
 *   - binary search on answer + "do these two windows match?"
 *   - LCP of two suffixes without building a suffix array   -> lcp()
 *   - dedupe substrings by hash (count distinct, group equal)
 *
 *   Prefer a REAL algorithm (Z, KMP, SA, SAM) when one fits exactly. Hashing is
 *   for when the problem is weird and you need something that just works.
 *
 * COMPLEXITY : O(n) build, O(1) per substring hash, O(log n) per lcp().
 *
 * WHY DOUBLE HASHING + RANDOM BASE
 *   Single 1e9 mod: a birthday collision is likely once you compare ~1e5+
 *   substrings. Two independent mods make the effective modulus ~1e18, which is
 *   safe. The base is randomized per run so a prepared anti-hash test (common on
 *   Codeforces open hacking) can't target you. ECPC is less adversarial, but
 *   this costs nothing.
 *
 * HOW TO USE
 *      Hashing H(s);
 *      H.get(l, r);                  // hash of s[l..r], inclusive, 0-based
 *      H.equal(l1, r1, l2, r2);      // O(1) substring equality
 *      H.lcp(i, j);                  // longest common prefix of suffixes i, j
 *
 *      // palindrome check: hash the string AND its reverse
 *      Hashing H(s), R(string(s.rbegin(), s.rend()));
 *      isPal(l, r) == H.get(l, r) == R.get(n-1-r, n-1-l)
 *
 * GOTCHAS
 *   - Inclusive [l, r], 0-based. get(l, r) with l > r returns the empty hash.
 *   - Two Hashing objects only compare meaningfully if they share the same
 *     base/mod. They do here — the bases are static, drawn once per PROGRAM run.
 *   - Characters are mapped with (c - 'a' + 1). The +1 matters: without it,
 *     "a", "aa", "aaa" would all hash to 0. If the alphabet isn't lowercase,
 *     change mapChar() — using raw c is fine too as long as it's never 0.
 *   - Storing hashes in a set/map: use the packed pair, or combine into one
 *     long long as h1 * MOD2 + h2.
 *
 * CSES : Palindrome Queries, Distinct Substrings (alt), Repeating Substring,
 *        Finding Borders / Periods (alt), String Matching (alt)
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>
#include <chrono>
#include <random>

using namespace std;

typedef long long ll;
typedef pair<int, int> Hash;

struct Hashing {
    static const ll MOD1 = 1000000007LL;
    static const ll MOD2 = 2000000011LL;   // both verified prime

    // Bases are drawn once per program run, shared by every Hashing object,
    // so hashes from different objects are directly comparable.
    static ll BASE1, BASE2;
    static vector<ll> pw1, pw2;

    static void ensurePowers(int n) {
        if (BASE1 == 0) {
            unsigned seed = chrono::steady_clock::now().time_since_epoch().count();
            mt19937 rng(seed);
            BASE1 = uniform_int_distribution<ll>(131, MOD1 - 2)(rng);
            BASE2 = uniform_int_distribution<ll>(137, MOD2 - 2)(rng);
            pw1.push_back(1);
            pw2.push_back(1);
        }
        while ((int)pw1.size() <= n) {
            pw1.push_back(pw1.back() * BASE1 % MOD1);
            pw2.push_back(pw2.back() * BASE2 % MOD2);
        }
    }

    // Map a character to a non-zero value. Change this for other alphabets.
    static ll mapChar(char c) { return (ll)(c - 'a' + 1); }

    int n;
    vector<ll> h1, h2;   // prefix hashes; h[i] covers s[0..i-1]

    Hashing() : n(0) {}
    Hashing(const string &s) { build(s); }

    void build(const string &s) {
        n = s.size();
        ensurePowers(n + 1);
        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        for (int i = 0; i < n; i++) {
            h1[i + 1] = (h1[i] * BASE1 + mapChar(s[i])) % MOD1;
            h2[i + 1] = (h2[i] * BASE2 + mapChar(s[i])) % MOD2;
        }
    }

    // Hash of s[l..r], inclusive, 0-based.
    Hash get(int l, int r) const {
        if (l > r) return Hash(0, 0);
        int len = r - l + 1;
        ll a = (h1[r + 1] - h1[l] % MOD1 * pw1[len]) % MOD1;
        ll b = (h2[r + 1] - h2[l] % MOD2 * pw2[len]) % MOD2;
        if (a < 0) a += MOD1;
        if (b < 0) b += MOD2;
        return Hash((int)a, (int)b);
    }

    bool equal(int l1, int r1, int l2, int r2) const {
        if (r1 - l1 != r2 - l2) return false;
        return get(l1, r1) == get(l2, r2);
    }

    // Longest common prefix of the suffixes starting at i and j. O(log n).
    int lcp(int i, int j) const {
        int lo = 0, hi = min(n - i, n - j);
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (equal(i, i + mid - 1, j, j + mid - 1)) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    }

    // Pack into one value for use as a map/set key.
    static ll pack(Hash h) { return (ll)h.first * MOD2 + h.second; }
};

ll Hashing::BASE1 = 0;
ll Hashing::BASE2 = 0;
vector<ll> Hashing::pw1;
vector<ll> Hashing::pw2;

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
#include <set>

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string s = "abacaba";
    int n = s.size();
    Hashing H(s);

    cout << "s = " << s << "\n\n";

    // --- O(1) substring equality --------------------------------------------
    // s[0..2] = "aba",  s[4..6] = "aba"
    cout << "s[0..2] == s[4..6] ? " << (H.equal(0, 2, 4, 6) ? "yes" : "no")
         << "  (expect yes)\n";
    cout << "s[0..2] == s[2..4] ? " << (H.equal(0, 2, 2, 4) ? "yes" : "no")
         << "  (expect no,  aba vs aca)\n\n";

    // --- palindrome checking via forward + reverse hashes --------------------
    string rev(s.rbegin(), s.rend());
    Hashing R(rev);
    cout << "palindrome checks:\n";
    for (int l = 0; l < n; l++) {
        for (int r = l; r < n; r++) {
            bool isPal = (H.get(l, r) == R.get(n - 1 - r, n - 1 - l));
            bool brute = true;
            for (int a = l, b = r; a < b; a++, b--)
                if (s[a] != s[b]) { brute = false; break; }
            if (isPal != brute) { cout << "  MISMATCH at [" << l << "," << r << "]\n"; }
        }
    }
    cout << "  all " << n * (n + 1) / 2 << " substrings agree with brute force\n";
    cout << "  longest: [0.." << n - 1 << "] \"" << s << "\" is a palindrome: "
         << ((H.get(0, n - 1) == R.get(0, n - 1)) ? "yes" : "no") << "\n\n";

    // --- LCP of suffixes -----------------------------------------------------
    cout << "lcp(suffix 0 \"abacaba\", suffix 4 \"aba\") = " << H.lcp(0, 4)
         << "  (expect 3)\n";
    cout << "lcp(suffix 0 \"abacaba\", suffix 2 \"acaba\") = " << H.lcp(0, 2)
         << "  (expect 1)\n\n";

    // --- counting distinct substrings by hash --------------------------------
    set<ll> seen;
    for (int l = 0; l < n; l++)
        for (int r = l; r < n; r++)
            seen.insert(Hashing::pack(H.get(l, r)));
    cout << "distinct substrings of \"" << s << "\" = " << seen.size()
         << "  (expect 21)\n";

    return 0;
}
