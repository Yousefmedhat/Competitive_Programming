/* =============================================================================
 * HASHING TREAP — substring hashes of a string you INSERT INTO and DELETE FROM
 * -----------------------------------------------------------------------------
 * USE WHEN
 *   The string changes LENGTH in the middle, not just at the ends:
 *     - "delete characters l..r, then ask if some range is a palindrome"
 *     - "insert character c at position p, then compare two substrings"
 *   This is the heaviest hashing tool here. Reach for it only when the cheaper
 *   ones genuinely cannot express the operation.
 *
 *   Static string          -> "Hashing (substring).cpp"   (O(1), by far cheapest)
 *   Push/pop at the ends   -> "Hashing.cpp"
 *   Point updates, fixed n -> "HashingSegmentTree.cpp"
 *   Insert/erase anywhere  -> THIS FILE
 *
 * COMPLEXITY : O(log n) expected per insert / delete / range-hash.
 *              Randomized (treap priorities), so "expected", not worst case.
 *
 * HOW IT WORKS (one line)
 *   A balanced BST keyed by POSITION (not by value). Each node caches the hash
 *   of its subtree; split/merge rebuild those caches via fix(). Because the key
 *   is implicit, inserting shifts every later position for free.
 *
 * HOW TO USE
 *      init();                       // ONCE per program — fills the pw table
 *      Treap a(s);                   // forward
 *      string f = s; reverse(f.begin(), f.end());
 *      Treap b(f);                   // reverse, for palindrome checks
 *      a.getHash(l, r);              // 1-INDEXED, inclusive
 *      a.addChar(pos, c);            // insert BEFORE position pos
 *      a.deleteRange(l, r);
 *
 * GOTCHAS
 *   - *** 1-INDEXED, like HashingSegmentTree.cpp. *** Positions run 1..n.
 *   - SINGLE modulus (1e9+7) only. That is weaker than the double hashing used
 *     elsewhere in this folder — fine for ECPC, risky against open hacking.
 *     Add a second mod if collisions would be fatal.
 *   - Keeping a reverse treap in sync is the whole trick for palindromes, and
 *     it is fiddly: `n` must be updated at the right MOMENT relative to the
 *     rev() calls (see the demo — deletion decrements n AFTER computing the
 *     mirrored bounds, insertion increments it BEFORE). Off-by-one here is the
 *     classic bug.
 *   - Nodes are `new`ed and never freed. Fine for one run; do not call this in
 *     a loop over many test cases without restarting.
 *   - `#define int long long` is active in this file. Do not paste it into a
 *     solution that relies on 32-bit int semantics.
 *
 * CSES : Palindrome Queries (the insert/delete variant)
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;
#define ll long long
#define int long long
const int N=1e6+5,mod=1e9+7;
ll base=31,pw[N+1];
void init()
{
    pw[0]=1;
    for(int i=1;i<N;i++)
    {
        pw[i]=(base*pw[i-1])%mod;
    }
}
std::mt19937_64 rnd(std::chrono::system_clock::now().time_since_epoch().count());
struct Treap{
    struct Node{
        int val,h=0;
        int pri=rnd(),sz=1;
        array<Node*,2>c={0,0};
        Node(){}
        Node(int k){
            val=h=k;
        }
    };
    Node*root=0;
    int getSize(Node*t)
    {
        return t?t->sz:0;
    }
    int getHash(Node*t)
    {
        return t?t->h:0;
    }
    Treap(string&s)
    {
        for(int i=0;i<s.size();i++)
        {
            root=merge(root,new Node(s[i]-'a'+1));
        }
    }
    Node*fix(Node*t)
    {
        t->sz=getSize(t->c[0])+getSize(t->c[1])+1;
        t->h=(((getHash(t->c[0])*base+t->val)%mod)*pw[getSize(t->c[1])]+getHash(t->c[1]))%mod;
        return t;
    }
    array<Node*,2>split(Node*t,int k)
    {
        if(!t) return {0,0};
        if(getSize(t->c[0])>=k)
        {
            auto ret=split(t->c[0],k);
            t->c[0]=ret[1];
            return {ret[0],fix(t)};
        }
        else
        {
            auto ret=split(t->c[1],k-getSize(t->c[0])-1);
            t->c[1]=ret[0];
            return {fix(t),ret[1]};
        }
    }
    Node*merge(Node*u,Node*v)
    {
        if(!u||!v) return u?u:v;
        if(u->pri>v->pri)
        {
            u->c[1]=merge(u->c[1],v);
            return fix(u);
        }
        else
        {
            v->c[0]=merge(u,v->c[0]);
            return fix(v);
        }
    }
    void deleteRange(int l,int r)
    {
        auto a=split(root,l-1);
        auto b=split(a[1],r-l+1);
        root=merge(a[0],b[1]);
    }
    int getHash(int l,int r)
    {
        auto a=split(root,l-1);
        auto b=split(a[1],r-l+1);
        int ret=b[0]->h;
        root=merge(a[0],merge(b[0],b[1]));
        return ret;
    }
    void addChar(int pos,char c)
    {
        auto a=split(root,pos-1);
        root=merge(merge(a[0],new Node(c-'a'+1)),a[1]);
    }
    void print(Node*t)
    {
        if(!t) return;
        print(t->c[0]);
        cout<<t->h<<' ';
        print(t->c[1]);
    }
};
int rev(int i,int n)
{
    return n-i+1;
}
/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */

// Brute-force reference so the demo proves itself. 1-indexed, inclusive.
bool brutePal(const string &t, int l, int r) {
    for (int a = l - 1, b = r - 1; a < b; a++, b--)
        if (t[a] != t[b]) return false;
    return true;
}

signed main()
{
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    init();                                  // ONCE, before building any treap

    string s = "abacaba";
    int n = s.size();

    string f = s;
    reverse(f.begin(), f.end());
    Treap a(s), b(f);                        // forward and reverse, kept in sync

    cout << "s = " << s << "   (1-indexed positions 1.." << n << ")\n\n";

    // --- query: is s[l..r] a palindrome? ------------------------------------
    cout << "palindrome queries:\n";
    bool ok = true;
    for (int l = 1; l <= n; l++)
        for (int r = l; r <= n; r++) {
            int l2 = rev(r, n), r2 = rev(l, n);      // mirrored bounds
            bool got  = (a.getHash(l, r) == b.getHash(l2, r2));
            bool want = brutePal(s, l, r);
            if (got != want) ok = false;
        }
    cout << "  all " << n * (n + 1) / 2 << " ranges match brute force: "
         << (ok ? "yes" : "NO") << "\n";
    cout << "  [1..7] \"abacaba\" -> "
         << ((a.getHash(1, 7) == b.getHash(1, 7)) ? "palindrome" : "not") << "\n\n";

    // --- DELETE a range ------------------------------------------------------
    // Remove positions 4..4 (the 'c'):  abacaba -> abaaba
    {
        int l = 4, r = 4;
        int l2 = rev(l, n), r2 = rev(r, n);   // mirror BEFORE shrinking n
        n -= (r - l + 1);
        a.deleteRange(l, r);
        b.deleteRange(r2, l2);
        s.erase(l - 1, r - l + 1);
        cout << "after deleteRange(4, 4) : " << s << "  (n = " << n << ")\n";
        cout << "  [1.." << n << "] -> "
             << ((a.getHash(1, n) == b.getHash(1, n)) ? "palindrome" : "not")
             << "   (abaaba -> palindrome)\n";
    }

    // --- INSERT a character --------------------------------------------------
    // Insert 'x' at position 3:  abaaba -> abxaaba
    {
        int pos = 3; char c = 'x';
        n++;                                   // grow n BEFORE mirroring
        a.addChar(pos, c);
        b.addChar(rev(pos, n), c);
        s.insert(s.begin() + (pos - 1), c);
        cout << "after addChar(3, 'x')   : " << s << "  (n = " << n << ")\n";
        cout << "  [1.." << n << "] -> "
             << ((a.getHash(1, n) == b.getHash(1, n)) ? "palindrome" : "not")
             << "   (abxaaba -> not)\n";
    }

    // --- re-verify everything against brute force after the edits ------------
    bool ok2 = true;
    for (int l = 1; l <= n; l++)
        for (int r = l; r <= n; r++) {
            int l2 = rev(r, n), r2 = rev(l, n);
            if ((a.getHash(l, r) == b.getHash(l2, r2)) != brutePal(s, l, r)) ok2 = false;
        }
    cout << "\nall ranges match brute force after edits: "
         << (ok2 ? "yes" : "NO") << "\n";

    return 0;
}
