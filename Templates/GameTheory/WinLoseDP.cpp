/* =============================================================================
 * GENERAL GAME SOLVER — win/lose and Grundy over ANY state type
 * -----------------------------------------------------------------------------
 * USE WHEN
 *   The position is not a single integer, so GrundyPatternFinder.cpp doesn't fit:
 *     - two or more coordinates:  (a, b), (row, col)
 *     - a token on a graph / DAG
 *     - a state that is a string, a bitmask, a small tuple
 *
 *   You supply a `moves` function from a state to the states reachable in one
 *   move. This memoizes and gives you both win/lose and the Grundy value.
 *
 * THE RULE, AGAIN (it never changes)
 *     grundy(s) = mex{ grundy(t) : s -> t }
 *     grundy(s) == 0  <=>  s is LOSING for the player to move
 *   A state with no moves gets mex of the empty set = 0 = LOSING. Normal play.
 *
 * COMPLEXITY : O(states * branching * log states) with the map memo.
 *              Fine for a few hundred thousand states. If you need more, swap
 *              the map for a vector indexed by an encoded state.
 *
 * HOW TO USE
 *      GameSolver<pair<int,int> > G([](pair<int,int> s) {
 *          vector<pair<int,int> > nxt;
 *          for (int i = 1; i <= s.first;  i++) nxt.push_back({s.first - i, s.second});
 *          for (int i = 1; i <= s.second; i++) nxt.push_back({s.first, s.second - i});
 *          return nxt;
 *      });
 *      G.winning({3, 5});      // bool
 *      G.grundy({3, 5});       // int
 *
 * GOTCHAS
 *   - THE STATE GRAPH MUST BE ACYCLIC. If a move can return to an earlier state,
 *     this recursion never terminates (or gives nonsense). Cyclic games need a
 *     different algorithm — retrograde analysis / BFS from terminal states.
 *     In practice: make sure every move strictly decreases something.
 *   - Deep recursion can blow the stack. If states chain more than ~1e5 deep,
 *     convert to an explicit stack or iterate in a topological order.
 *   - The state type needs operator< for the map. pair, tuple, string, int are
 *     all fine out of the box; a custom struct needs one written.
 *   - If you only need win/lose (single game, never combined with others), you
 *     can stop at winning(). Grundy values are only *needed* when independent
 *     games are summed.
 *
 * ECPC : Hagras Game (Q3 J, Lvl 4 — Euclidean-style, 2-coordinate state),
 *        Astra Colony (2026 D1 A, Lvl 4)
 * ============================================================================= */

#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <utility>
#include <functional>
#include <algorithm>
#include <cmath>

using namespace std;

template <class T>
struct GameSolver {
    map<T, int> memo;
    function<vector<T>(T)> moves;

    GameSolver() {}
    GameSolver(function<vector<T>(T)> mv) : moves(mv) {}

    int grundy(const T &s) {
        typename map<T, int>::iterator it = memo.find(s);
        if (it != memo.end()) return it->second;

        memo[s] = 0;                       // provisional, guards against re-entry
        vector<T> nxt = moves(s);
        set<int> seen;
        for (size_t i = 0; i < nxt.size(); i++) seen.insert(grundy(nxt[i]));

        int mex = 0;
        while (seen.count(mex)) mex++;
        memo[s] = mex;
        return mex;
    }

    bool winning(const T &s) { return grundy(s) != 0; }
    bool losing(const T &s) { return grundy(s) == 0; }

    // Best move from s: any move to a state with grundy 0. Returns false if lost.
    bool bestMove(const T &s, T &out) {
        vector<T> nxt = moves(s);
        for (size_t i = 0; i < nxt.size(); i++)
            if (grundy(nxt[i]) == 0) { out = nxt[i]; return true; }
        return false;
    }
};

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    // ===== DEMO 1: two piles, remove any amount from ONE pile ==============
    // This is 2-pile Nim, so the answer must come out as a XOR b.
    // Verifying a brute force against known theory is how you trust the tool.
    cout << "DEMO 1 — two-pile Nim by brute force, checked against a XOR b\n";
    {
        GameSolver<pair<int, int> > G([](pair<int, int> s) {
            vector<pair<int, int> > nxt;
            for (int i = 1; i <= s.first; i++)  nxt.push_back(make_pair(s.first - i, s.second));
            for (int i = 1; i <= s.second; i++) nxt.push_back(make_pair(s.first, s.second - i));
            return nxt;
        });
        bool ok = true;
        for (int a = 0; a <= 12 && ok; a++)
            for (int b = 0; b <= 12; b++)
                if (G.grundy(make_pair(a, b)) != (a ^ b)) { ok = false; break; }
        cout << "  grundy(a,b) == a^b for all a,b <= 12 : "
             << (ok ? "CONFIRMED" : "MISMATCH") << "\n";
    }

    // ===== DEMO 2: WYTHOFF'S GAME ==========================================
    // Two piles. Remove any amount from ONE pile, OR the SAME amount from BOTH.
    // The losing positions are famously the golden-ratio pairs — a pattern you
    // would never guess, but the brute force hands it to you.
    cout << "\nDEMO 2 — Wythoff's game (remove from one pile, or equally from both)\n";
    {
        GameSolver<pair<int, int> > W([](pair<int, int> s) {
            vector<pair<int, int> > nxt;
            for (int i = 1; i <= s.first; i++)  nxt.push_back(make_pair(s.first - i, s.second));
            for (int i = 1; i <= s.second; i++) nxt.push_back(make_pair(s.first, s.second - i));
            int m = min(s.first, s.second);
            for (int i = 1; i <= m; i++)        nxt.push_back(make_pair(s.first - i, s.second - i));
            return nxt;
        });

        cout << "  losing positions (a <= b, both <= 20):\n    ";
        vector<pair<int, int> > lost;
        for (int a = 0; a <= 20; a++)
            for (int b = a; b <= 20; b++)
                if (W.losing(make_pair(a, b))) lost.push_back(make_pair(a, b));
        for (size_t i = 0; i < lost.size(); i++)
            cout << "(" << lost[i].first << "," << lost[i].second << ") ";
        cout << "\n";

        // check against the closed form: ( floor(k*phi), floor(k*phi^2) )
        double phi = (1.0 + sqrt(5.0)) / 2.0;
        cout << "  golden-ratio prediction floor(k*phi), floor(k*phi^2):\n    ";
        bool match = true;
        for (int k = 0; k < (int)lost.size(); k++) {
            int a = (int)floor(k * phi);
            int b = (int)floor(k * phi * phi);
            if (a > 20 || b > 20) break;
            cout << "(" << a << "," << b << ") ";
            if (make_pair(a, b) != lost[k]) match = false;
        }
        cout << "\n  formula matches brute force: " << (match ? "YES" : "NO") << "\n";
        cout << "  <- you did not derive the golden ratio. You printed the table.\n";
    }

    // ===== DEMO 3: a game on a DAG =========================================
    // Token on a node; a move follows an edge; stuck = lose.
    cout << "\nDEMO 3 — token on a DAG\n";
    {
        // 0 -> 1,2   1 -> 3   2 -> 3,4   3 -> (none)   4 -> 3
        vector<vector<int> > adj(5);
        adj[0].push_back(1); adj[0].push_back(2);
        adj[1].push_back(3);
        adj[2].push_back(3); adj[2].push_back(4);
        adj[4].push_back(3);

        GameSolver<int> D([&adj](int v) { return adj[v]; });
        for (int v = 0; v < 5; v++)
            cout << "  node " << v << ": grundy = " << D.grundy(v)
                 << "  -> " << (D.winning(v) ? "WINNING" : "LOSING") << "\n";

        int to;
        if (D.bestMove(0, to))
            cout << "  from node 0, move to node " << to << " (a losing position)\n";
    }

    // ===== DEMO 4: independent games combine by XOR ========================
    cout << "\nDEMO 4 — two independent DAG games played side by side\n";
    {
        vector<vector<int> > adj(5);
        adj[0].push_back(1); adj[0].push_back(2);
        adj[1].push_back(3);
        adj[2].push_back(3); adj[2].push_back(4);
        adj[4].push_back(3);
        GameSolver<int> D([&adj](int v) { return adj[v]; });

        int g = D.grundy(0) ^ D.grundy(2);
        cout << "  tokens on nodes 0 and 2: " << D.grundy(0) << " ^ " << D.grundy(2)
             << " = " << g << " -> first player "
             << (g ? "WINS" : "LOSES") << "\n";
        int g2 = D.grundy(1) ^ D.grundy(4);
        cout << "  tokens on nodes 1 and 4: " << D.grundy(1) << " ^ " << D.grundy(4)
             << " = " << g2 << " -> first player "
             << (g2 ? "WINS" : "LOSES") << "\n";
    }

    return 0;
}
