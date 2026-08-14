/* =============================================================================
 * NIM AND ITS NAMED VARIANTS — recognize these, don't re-derive them
 * -----------------------------------------------------------------------------
 * These are the handful of games that show up often enough to memorize. If the
 * statement matches one of these, you skip the brute force entirely.
 * If it does NOT match, go to GrundyPatternFinder.cpp.
 *
 * ---------------------------------------------------------------------------
 * 1. NORMAL NIM
 *    Piles of stones. Remove any positive number from ONE pile. No moves = lose.
 *    -> FIRST player wins  iff  XOR of all pile sizes != 0.
 *    Because g(pile of size n) = n, and independent games XOR.
 *
 * 2. MISERE NIM  (taking the LAST stone LOSES)
 *    -> If EVERY pile has size <= 1: first wins iff the number of piles is EVEN.
 *       Otherwise (some pile >= 2): same rule as normal Nim, XOR != 0.
 *    This is the one exception where misère has a clean answer. For general
 *    games, misère is genuinely hard — Grundy theory does not carry over.
 *
 * 3. BASH GAME  (one pile, remove between 1 and k stones)
 *    -> Losing iff n % (k+1) == 0.   Grundy value is n % (k+1).
 *
 * 4. STAIRCASE NIM
 *    Coins on steps 0..n. A move takes coins from step i down to step i-1.
 *    Coins reaching step 0 are dead. No moves = lose.
 *    -> Only the ODD-indexed steps matter: XOR of counts at odd steps.
 *       (Moving from an even step is a "wasted" move the opponent can mirror.)
 *
 * 5. NIM WITH A MOVE LIMIT PER PILE  (remove 1..k from a chosen pile)
 *    -> Grundy of a pile is n % (k+1); XOR those.
 *
 * 6. MOORE'S NIM_k  (you may take from up to k piles at once)
 *    -> Losing iff, for EVERY bit position, the number of piles with that bit
 *       set is divisible by (k+1). (Normal Nim is the case k = 1.)
 *
 * ---------------------------------------------------------------------------
 * THE ONE SENTENCE THAT MAKES ALL OF THIS WORK
 *   Independent games combine by XOR of their Grundy values, and a position is
 *   LOSING exactly when that XOR is 0.
 *
 * GOTCHAS
 *   - "Last to move WINS" is normal play (all the above assume it, except #2).
 *     Read that line in the statement carefully — it flips the whole answer.
 *   - Piles of size 0 contribute 0 and can be ignored.
 *   - XOR can exceed int range only if pile sizes do; use long long if n > 2e9.
 *   - Staircase Nim: indices matter. Getting the parity backwards is the classic
 *     bug — step 1 is odd, step 0 is dead.
 *
 * ECPC : Temporal Paradox (Q1 D, Lvl 3), Firas Market's Binary Game (Q6 F, Lvl 3),
 *        The Tree of Baghdad (Q8 B, Lvl 4 — zero-XOR subtree removal)
 * ============================================================================= */

#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <utility>
#include <algorithm>

using namespace std;

// 1. Normal Nim: true if the FIRST player wins.
bool nimFirstWins(const vector<int> &piles) {
    int x = 0;
    for (size_t i = 0; i < piles.size(); i++) x ^= piles[i];
    return x != 0;
}

// 2. Misere Nim: true if the FIRST player wins (taking the last stone LOSES).
bool misereNimFirstWins(const vector<int> &piles) {
    int x = 0, maxPile = 0, count = 0;
    for (size_t i = 0; i < piles.size(); i++) {
        x ^= piles[i];
        maxPile = max(maxPile, piles[i]);
        if (piles[i] > 0) count++;
    }
    if (maxPile <= 1) return count % 2 == 0;   // all piles are 0 or 1
    return x != 0;                             // otherwise identical to normal
}

// 3. Bash game: one pile of n, remove 1..k. True if FIRST wins.
bool bashGameFirstWins(int n, int k) { return n % (k + 1) != 0; }

// 5. Nim with per-move limit k on each pile.
bool limitedNimFirstWins(const vector<int> &piles, int k) {
    int x = 0;
    for (size_t i = 0; i < piles.size(); i++) x ^= piles[i] % (k + 1);
    return x != 0;
}

// 4. Staircase Nim: coins[i] = number of coins on step i. Step 0 is dead.
bool staircaseNimFirstWins(const vector<int> &coins) {
    int x = 0;
    for (size_t i = 1; i < coins.size(); i += 2) x ^= coins[i];   // ODD steps only
    return x != 0;
}

// 6. Moore's Nim_k: may remove from 1..k piles in one move.
bool mooreNimFirstWins(const vector<int> &piles, int k) {
    for (int bit = 0; bit < 31; bit++) {
        int c = 0;
        for (size_t i = 0; i < piles.size(); i++) if (piles[i] >> bit & 1) c++;
        if (c % (k + 1) != 0) return true;
    }
    return false;
}

// The winning MOVE in normal Nim: which pile to take from, and how much.
// Returns {pile index, stones to remove}, or {-1,-1} if the position is lost.
pair<int, int> nimWinningMove(const vector<int> &piles) {
    int x = 0;
    for (size_t i = 0; i < piles.size(); i++) x ^= piles[i];
    if (x == 0) return make_pair(-1, -1);
    for (size_t i = 0; i < piles.size(); i++) {
        int target = piles[i] ^ x;             // what this pile should become
        if (target < piles[i]) return make_pair((int)i, piles[i] - target);
    }
    return make_pair(-1, -1);                  // unreachable when x != 0
}

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */

// Brute-force win/lose over a full multi-pile Nim state, to prove the XOR rule.
bool bruteNim(vector<int> piles, bool misere) {
    sort(piles.begin(), piles.end());
    static map<pair<vector<int>, bool>, bool> memo;
    // strip zeros for a canonical key
    vector<int> key;
    for (size_t i = 0; i < piles.size(); i++) if (piles[i]) key.push_back(piles[i]);
    sort(key.begin(), key.end());
    if (key.empty()) return misere;            // no moves: normal->lose, misere->win
    auto it = memo.find(make_pair(key, misere));
    if (it != memo.end()) return it->second;
    bool win = false;
    for (size_t i = 0; i < key.size() && !win; i++)
        for (int take = 1; take <= key[i] && !win; take++) {
            vector<int> nxt = key;
            nxt[i] -= take;
            if (!bruteNim(nxt, misere)) win = true;
        }
    memo[make_pair(key, misere)] = win;
    return win;
}

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    // ---- normal Nim, verified against brute force -------------------------
    cout << "NORMAL NIM — XOR rule vs brute force\n";
    int bad = 0;
    for (int a = 0; a <= 5; a++)
        for (int b = 0; b <= 5; b++)
            for (int c = 0; c <= 5; c++) {
                vector<int> p;
                p.push_back(a); p.push_back(b); p.push_back(c);
                if (nimFirstWins(p) != bruteNim(p, false)) {
                    if (++bad < 4)
                        cout << "  MISMATCH at (" << a << "," << b << "," << c << ")\n";
                }
            }
    cout << "  all 216 three-pile states up to size 5: "
         << (bad ? "MISMATCHES" : "XOR rule confirmed") << "\n\n";

    // ---- misere Nim -------------------------------------------------------
    cout << "MISERE NIM — taking the last stone LOSES\n";
    bad = 0;
    for (int a = 0; a <= 4; a++)
        for (int b = 0; b <= 4; b++)
            for (int c = 0; c <= 4; c++) {
                vector<int> p;
                p.push_back(a); p.push_back(b); p.push_back(c);
                if (misereNimFirstWins(p) != bruteNim(p, true)) {
                    if (++bad < 4)
                        cout << "  MISMATCH at (" << a << "," << b << "," << c << ")\n";
                }
            }
    cout << "  all 125 states up to size 4: "
         << (bad ? "MISMATCHES" : "misere rule confirmed") << "\n";
    {
        vector<int> p;
        p.push_back(1); p.push_back(1); p.push_back(1);
        cout << "  {1,1,1} all piles <= 1, 3 piles (odd) -> first "
             << (misereNimFirstWins(p) ? "WINS" : "LOSES")
             << "   (normal Nim would say WINS)\n";
    }

    // ---- Bash game --------------------------------------------------------
    cout << "\nBASH GAME — one pile, remove 1..k\n";
    cout << "  n=10 k=3 -> 10 % 4 = 2 != 0 -> first "
         << (bashGameFirstWins(10, 3) ? "WINS" : "LOSES") << "\n";
    cout << "  n=12 k=3 -> 12 % 4 = 0      -> first "
         << (bashGameFirstWins(12, 3) ? "WINS" : "LOSES") << "\n";

    // ---- staircase Nim ----------------------------------------------------
    cout << "\nSTAIRCASE NIM — only ODD steps count\n";
    {
        vector<int> coins;
        coins.push_back(3); coins.push_back(1); coins.push_back(4); coins.push_back(1);
        cout << "  steps [3,1,4,1] -> XOR of steps 1,3 = 1^1 = 0 -> first "
             << (staircaseNimFirstWins(coins) ? "WINS" : "LOSES") << "\n";
        coins[1] = 2;
        cout << "  steps [3,2,4,1] -> XOR of steps 1,3 = 2^1 = 3 -> first "
             << (staircaseNimFirstWins(coins) ? "WINS" : "LOSES") << "\n";
    }

    // ---- the actual winning move ------------------------------------------
    cout << "\nFINDING THE WINNING MOVE (normal Nim)\n";
    {
        vector<int> p;
        p.push_back(3); p.push_back(4); p.push_back(5);
        pair<int, int> mv = nimWinningMove(p);
        cout << "  piles {3,4,5}, XOR = " << (3 ^ 4 ^ 5) << " -> take "
             << mv.second << " from pile " << mv.first << "\n";
        p[mv.first] -= mv.second;
        cout << "  now {" << p[0] << "," << p[1] << "," << p[2]
             << "}, XOR = " << (p[0] ^ p[1] ^ p[2]) << " -> opponent is lost\n";
    }

    return 0;
}
