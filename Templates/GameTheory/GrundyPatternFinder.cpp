/* =============================================================================
 * GRUNDY PATTERN FINDER — the single most useful game-theory tool in a contest
 * -----------------------------------------------------------------------------
 * THE WORKFLOW THIS TEMPLATE EXISTS FOR
 *   You will almost never *derive* a game's answer. You will:
 *      1. write down what the legal moves are        (the only thinking step)
 *      2. brute-force Grundy values for n = 0..60    (this file)
 *      3. stare at the printout until a pattern appears
 *      4. verify the guess against the table         (this file)
 *      5. code the one-liner
 *   Steps 2 and 4 are mechanical. That is what makes game theory cheap to train.
 *
 * WHAT A GRUNDY VALUE IS
 *   g(pos) = mex{ g(next) : next reachable from pos }
 *   where mex = smallest non-negative integer NOT in the set.
 *
 *   g(pos) == 0  <=>  pos is LOSING for the player to move.
 *   g(pos) != 0  <=>  pos is WINNING.
 *
 *   Why bother with a number instead of just win/lose? Because when a game
 *   splits into INDEPENDENT sub-games played side by side, the whole position's
 *   Grundy value is the XOR of the parts. Win/lose alone cannot be combined;
 *   Grundy values can. That is the entire point.
 *
 * USE WHEN
 *   - a single-pile / single-counter game with a fixed move set
 *   - any game where a position is described by ONE integer
 *   - you need to find the losing positions and suspect a pattern
 *   - several independent piles -> compute g per pile, XOR them
 *
 *   State is NOT a single integer? Use WinLoseDP.cpp instead.
 *   Plain Nim or a known variant? Use Nim.cpp, no brute force needed.
 *
 * COMPLEXITY : O(N * branching). N = 60..1000 is plenty to spot a pattern.
 *
 * HOW TO USE
 *      // "from n you may move to n-1, n-2, or n-3"
 *      GrundyTable G(60, [](int n) {
 *          vector<int> nxt;
 *          for (int m : {1, 2, 3}) if (m <= n) nxt.push_back(n - m);
 *          return nxt;
 *      });
 *      G.print();                       // eyeball it
 *      G.printLosing();                 // just the g == 0 positions
 *      G.findPeriod();                  // auto-detect eventual periodicity
 *      G.verify([](int n){ return n % 4 == 0; });   // check your guess
 *
 * GOTCHAS
 *   - This is NORMAL play: no moves available => you LOSE. Misère (last move
 *     loses) is a different game — see Nim.cpp for the misère Nim rule; for
 *     general misère games Grundy theory does NOT simply apply.
 *   - The lambda must return only REACHABLE, VALID states, all < n. If a move
 *     can increase n the whole approach breaks (the recursion needs an order).
 *   - Patterns often only start after a few irregular values. findPeriod()
 *     reports a start offset for exactly that reason — don't assume it holds
 *     from n = 0.
 *   - A pattern verified up to 60 is a STRONG hint, not a proof. It is normally
 *     good enough for a contest; if the checker disagrees, extend N and re-look.
 *
 * ECPC : Temporal Paradox (Q1 D, Lvl 3), Firas Market's Binary Game (Q6 F, Lvl 3),
 *        Hagras Game (Q3 J, Lvl 4)
 * ============================================================================= */

#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <functional>
#include <algorithm>

using namespace std;

struct GrundyTable {
    int N;
    vector<int> g;

    GrundyTable() : N(0) {}

    // moves(n) must return every state reachable from n in one move.
    // Every returned state must be < n.
    GrundyTable(int maxN, function<vector<int>(int)> moves) { build(maxN, moves); }

    void build(int maxN, function<vector<int>(int)> moves) {
        N = maxN;
        g.assign(N + 1, 0);
        for (int n = 0; n <= N; n++) {
            vector<int> nxt = moves(n);
            set<int> seen;
            for (size_t i = 0; i < nxt.size(); i++) {
                int to = nxt[i];
                if (to >= 0 && to < n) seen.insert(g[to]);
            }
            int mex = 0;
            while (seen.count(mex)) mex++;
            g[n] = mex;                     // no moves -> empty set -> mex 0 -> LOSING
        }
    }

    int operator[](int n) const { return g[n]; }
    bool losing(int n) const { return g[n] == 0; }

    void print(int upto = -1) const {
        if (upto < 0 || upto > N) upto = min(N, 40);
        cout << "  n : ";
        for (int i = 0; i <= upto; i++) cout << (i % 10) << ' ';
        cout << "\n  g : ";
        for (int i = 0; i <= upto; i++) {
            if (g[i] <= 9) cout << g[i] << ' ';
            else cout << '+' << ' ';        // 2-digit values would break alignment
        }
        cout << "\n  W/L: ";
        for (int i = 0; i <= upto; i++) cout << (g[i] ? 'W' : 'L') << ' ';
        cout << "\n";
    }

    void printLosing(int upto = -1) const {
        if (upto < 0 || upto > N) upto = N;
        cout << "  losing positions (g = 0): ";
        int shown = 0;
        for (int i = 0; i <= upto && shown < 25; i++)
            if (!g[i]) { cout << i << ' '; shown++; }
        cout << (shown >= 25 ? "...\n" : "\n");
    }

    // Look for eventual periodicity: the smallest period p, and the smallest
    // start s, such that g[n] == g[n + p] for every n >= s.
    // Prints and returns {start, period}, or {-1,-1} if nothing convincing.
    pair<int, int> findPeriod() const {
        // require the pattern to repeat at least 3 full times to be believable
        for (int p = 1; p <= N / 3; p++) {
            for (int s = 0; s + 3 * p <= N; s++) {
                bool ok = true;
                for (int n = s; n + p <= N && ok; n++)
                    if (g[n] != g[n + p]) ok = false;
                if (ok) {
                    cout << "  PERIOD FOUND: from n = " << s
                         << " onward, g repeats every " << p << "\n    cycle: ";
                    for (int i = s; i < s + p; i++) cout << g[i] << ' ';
                    cout << "\n";
                    return make_pair(s, p);
                }
            }
        }
        cout << "  no simple period found up to N = " << N
             << " (try a bigger N, or the pattern isn't periodic)\n";
        return make_pair(-1, -1);
    }

    // Check a guessed rule for "is this position losing?" against the table.
    bool verify(function<bool(int)> guessLosing, int upto = -1) const {
        if (upto < 0 || upto > N) upto = N;
        for (int n = 0; n <= upto; n++)
            if (guessLosing(n) != (g[n] == 0)) {
                cout << "  GUESS WRONG at n = " << n << ": you said "
                     << (guessLosing(n) ? "LOSING" : "WINNING")
                     << ", table says " << (g[n] ? "WINNING" : "LOSING") << "\n";
                return false;
            }
        cout << "  guess matches the table for all n <= " << upto << "\n";
        return true;
    }

    // Check a guessed CLOSED FORM for the Grundy value itself.
    bool verifyGrundy(function<int(int)> guess, int upto = -1) const {
        if (upto < 0 || upto > N) upto = N;
        for (int n = 0; n <= upto; n++)
            if (guess(n) != g[n]) {
                cout << "  GUESS WRONG at n = " << n << ": you said " << guess(n)
                     << ", table says " << g[n] << "\n";
                return false;
            }
        cout << "  Grundy formula matches for all n <= " << upto << "\n";
        return true;
    }
};

// Convenience: Grundy value of a whole position made of INDEPENDENT piles.
int xorAll(const GrundyTable &G, const vector<int> &piles) {
    int x = 0;
    for (size_t i = 0; i < piles.size(); i++) x ^= G[piles[i]];
    return x;
}

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    // ===== GAME 1: remove 1, 2, or 3 stones =================================
    cout << "GAME 1 — remove 1, 2 or 3 stones\n";
    GrundyTable G1(60, [](int n) {
        vector<int> nxt;
        int mv[] = {1, 2, 3};
        for (int i = 0; i < 3; i++) if (mv[i] <= n) nxt.push_back(n - mv[i]);
        return nxt;
    });
    G1.print(20);
    G1.printLosing(40);
    G1.findPeriod();
    cout << "  guess: losing iff n % 4 == 0 ->\n";
    G1.verify([](int n) { return n % 4 == 0; });
    cout << "  guess: g(n) = n % 4 ->\n";
    G1.verifyGrundy([](int n) { return n % 4; });

    // ===== GAME 2: remove 1 or 4 stones =====================================
    cout << "\nGAME 2 — remove 1 or 4 stones\n";
    GrundyTable G2(60, [](int n) {
        vector<int> nxt;
        int mv[] = {1, 4};
        for (int i = 0; i < 2; i++) if (mv[i] <= n) nxt.push_back(n - mv[i]);
        return nxt;
    });
    G2.print(22);
    G2.findPeriod();
    cout << "  guess: losing iff n % 5 == 0 or n % 5 == 2 ->\n";
    G2.verify([](int n) { return n % 5 == 0 || n % 5 == 2; });

    // ===== GAME 3: remove any PROPER DIVISOR of n ===========================
    // A case where the pattern is not "n mod k" — it's about powers of two.
    cout << "\nGAME 3 — remove any proper divisor of n (1 <= d < n, d | n)\n";
    GrundyTable G3(60, [](int n) {
        vector<int> nxt;
        for (int d = 1; d < n; d++) if (n % d == 0) nxt.push_back(n - d);
        return nxt;
    });
    G3.print(24);
    cout << "  first guess: losing iff n is odd ->\n";
    G3.verify([](int n) { return n % 2 == 1; });          // deliberately WRONG
    cout << "  ^ this is exactly why you verify: n = 0 is the exception.\n";
    cout << "  corrected: losing iff n == 0 or n is odd ->\n";
    G3.verify([](int n) { return n == 0 || n % 2 == 1; });
    cout << "  and the Grundy value itself is the power of 2 dividing n:\n";
    G3.verifyGrundy([](int n) {
        if (n == 0) return 0;
        int k = 0;
        while (n % 2 == 0) { n /= 2; k++; }
        return k;
    });

    // ===== GAME 4: independent piles -> XOR the Grundy values ===============
    cout << "\nGAME 4 — three piles, game 1's rules, XOR to combine\n";
    vector<int> piles;
    piles.push_back(5); piles.push_back(9); piles.push_back(14);
    cout << "  piles {5, 9, 14}: g = " << G1[5] << " ^ " << G1[9] << " ^ " << G1[14]
         << " = " << xorAll(G1, piles) << "\n";
    cout << "  -> " << (xorAll(G1, piles) ? "FIRST player wins" : "SECOND player wins") << "\n";

    piles.clear();
    piles.push_back(4); piles.push_back(8); piles.push_back(12);
    cout << "  piles {4, 8, 12}: g = " << G1[4] << " ^ " << G1[8] << " ^ " << G1[12]
         << " = " << xorAll(G1, piles) << "\n";
    cout << "  -> " << (xorAll(G1, piles) ? "FIRST player wins" : "SECOND player wins")
         << "   (all multiples of 4, so all g = 0)\n";

    // ===== sanity: 2-pile Nim via brute force must equal a XOR b ============
    cout << "\nSANITY CHECK — brute-forced 1-pile Nim grundy must be g(n) = n\n";
    GrundyTable NimG(40, [](int n) {
        vector<int> nxt;
        for (int to = 0; to < n; to++) nxt.push_back(to);   // remove any amount
        return nxt;
    });
    NimG.verifyGrundy([](int n) { return n; });

    return 0;
}
