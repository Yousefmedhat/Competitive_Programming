/* =============================================================================
 * GRUNDY ON TREES — the "colon principle"
 * -----------------------------------------------------------------------------
 * THE GAME
 *   A rooted tree. A move deletes one edge; everything that is now disconnected
 *   from the root falls off and is gone. Whoever cannot move loses.
 *   (This is Green Hackenbush on a tree.)
 *
 * THE RULE — memorize this one line
 *
 *       grundy(v) = XOR over children c of ( grundy(c) + 1 )
 *
 *   A leaf has no children, so grundy(leaf) = 0.
 *   The "+1" accounts for the edge joining v to that child.
 *
 *   This is called the COLON PRINCIPLE: a branch hanging off a vertex can be
 *   replaced by a single path of length equal to its Grundy value, without
 *   changing the game. Which is exactly why the XOR-of-(child+1) works.
 *
 * USE WHEN
 *   - "players alternately cut edges of a tree, disconnected parts are removed"
 *   - a forest: XOR the roots' Grundy values
 *   - any tree game where a subtree behaves independently of its siblings
 *
 * COMPLEXITY : O(n), one DFS.
 *
 * HOW TO USE
 *      TreeGame T(n);
 *      T.addEdge(u, v);          // 0-based, undirected
 *      T.solve(root);
 *      T.g[root];                // Grundy value of the whole tree
 *      T.firstWins(root);        // bool
 *
 * GOTCHAS
 *   - ROOT MATTERS. The game is defined relative to the root (that's what
 *     "disconnected from the root" means). Re-rooting changes the answer.
 *   - Recursion depth is the tree height. For n up to 1e5 with a path-shaped
 *     tree you will blow the stack — use the iterative version below.
 *   - For a FOREST, XOR the Grundy values of every root.
 *   - This is the EDGE-deletion game. A vertex-deletion game, or one where the
 *     removed component stays in play, is a DIFFERENT game — brute force it
 *     with WinLoseDP.cpp instead of assuming this formula.
 *
 * ECPC : The Tree of Baghdad (Q8 B, Lvl 4 — trees + game theory)
 * ============================================================================= */

#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

struct TreeGame {
    int n;
    vector<vector<int> > adj;
    vector<int> g;

    TreeGame(int n_) : n(n_), adj(n_), g(n_, 0) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Recursive: fine while the tree is shallow.
    void dfs(int v, int parent) {
        g[v] = 0;
        for (size_t i = 0; i < adj[v].size(); i++) {
            int c = adj[v][i];
            if (c == parent) continue;
            dfs(c, v);
            g[v] ^= (g[c] + 1);          // <-- the colon principle
        }
    }

    void solve(int root) { dfs(root, -1); }

    // Iterative version — use this when the tree can be deep (n large).
    void solveIterative(int root) {
        g.assign(n, 0);
        vector<int> par(n, -1), order;
        order.reserve(n);
        vector<int> stk;
        stk.push_back(root);
        par[root] = root;
        while (!stk.empty()) {
            int v = stk.back(); stk.pop_back();
            order.push_back(v);
            for (size_t i = 0; i < adj[v].size(); i++) {
                int c = adj[v][i];
                if (par[c] == -1) { par[c] = v; stk.push_back(c); }
            }
        }
        // children come after parents in `order`, so walk it backwards
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int v = order[i];
            if (v != root) g[par[v]] ^= (g[v] + 1);
        }
    }

    bool firstWins(int root) { return g[root] != 0; }
};

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */

// Brute force: state = bitmask of surviving edges. A move deletes an edge, then
// every vertex no longer reachable from the root drops out (its edges die too).
// Only usable for tiny trees — its whole job is to prove the formula.
struct BruteTree {
    int n, m;
    vector<pair<int, int> > edges;
    map<int, int> memo;

    int reachableMask(int mask, int root) {
        // returns the submask of edges still connected to the root
        vector<vector<int> > a(n);
        for (int e = 0; e < m; e++)
            if (mask >> e & 1) {
                a[edges[e].first].push_back(edges[e].second);
                a[edges[e].second].push_back(edges[e].first);
            }
        vector<char> seen(n, 0);
        vector<int> stk;
        stk.push_back(root); seen[root] = 1;
        while (!stk.empty()) {
            int v = stk.back(); stk.pop_back();
            for (size_t i = 0; i < a[v].size(); i++)
                if (!seen[a[v][i]]) { seen[a[v][i]] = 1; stk.push_back(a[v][i]); }
        }
        int out = 0;
        for (int e = 0; e < m; e++)
            if ((mask >> e & 1) && seen[edges[e].first] && seen[edges[e].second])
                out |= 1 << e;
        return out;
    }

    int grundy(int mask, int root) {
        map<int, int>::iterator it = memo.find(mask);
        if (it != memo.end()) return it->second;
        set<int> seen;
        for (int e = 0; e < m; e++) {
            if (!(mask >> e & 1)) continue;
            int nxt = reachableMask(mask ^ (1 << e), root);
            seen.insert(grundy(nxt, root));
        }
        int mex = 0;
        while (seen.count(mex)) mex++;
        memo[mask] = mex;
        return mex;
    }
};

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    // ---- a worked example -------------------------------------------------
    //        0
    //       / \
    //      1   2
    //     /   / \
    //    3   4   5
    cout << "TREE:      0\n          / \\\n         1   2\n        /   / \\\n       3   4   5\n\n";
    TreeGame T(6);
    T.addEdge(0, 1); T.addEdge(0, 2);
    T.addEdge(1, 3);
    T.addEdge(2, 4); T.addEdge(2, 5);
    T.solve(0);

    for (int v = 0; v < 6; v++) cout << "  grundy(" << v << ") = " << T.g[v] << "\n";
    cout << "\n  root grundy = " << T.g[0] << " -> first player "
         << (T.firstWins(0) ? "WINS" : "LOSES") << "\n";
    cout << "  check by hand: g(3)=0 so g(1)=0+1=1;  g(4)=g(5)=0 so g(2)=1^1=0;\n";
    cout << "                 g(0) = (g(1)+1) ^ (g(2)+1) = 2 ^ 1 = 3\n";

    // ---- iterative must agree with recursive ------------------------------
    vector<int> rec = T.g;
    T.solveIterative(0);
    bool same = (rec == T.g);
    cout << "\n  iterative version agrees with recursive: " << (same ? "yes" : "NO") << "\n";

    // ---- prove the formula against brute force on many random trees -------
    cout << "\nVERIFYING the colon principle against brute force\n";
    int bad = 0, tested = 0;
    unsigned seed = 12345;
    for (int trial = 0; trial < 200; trial++) {
        int n = 2 + (seed = seed * 1103515245u + 12345u) / 65536 % 7;   // 2..8 nodes
        TreeGame TG(n);
        BruteTree B;
        B.n = n;
        for (int v = 1; v < n; v++) {
            int p = (seed = seed * 1103515245u + 12345u) / 65536 % v;   // random parent
            TG.addEdge(p, v);
            B.edges.push_back(make_pair(p, v));
        }
        B.m = B.edges.size();
        TG.solve(0);
        B.memo.clear();
        int want = B.grundy((1 << B.m) - 1, 0);
        tested++;
        if (TG.g[0] != want) {
            if (++bad < 4)
                cout << "  MISMATCH n=" << n << " formula=" << TG.g[0]
                     << " brute=" << want << "\n";
        }
    }
    cout << "  " << tested << " random trees (2-8 nodes): "
         << (bad ? "MISMATCHES FOUND" : "colon principle CONFIRMED") << "\n";

    // ---- a forest ---------------------------------------------------------
    cout << "\nFOREST — XOR the roots\n";
    {
        TreeGame A(3);
        A.addEdge(0, 1); A.addEdge(1, 2);      // a path of 2 edges
        A.solve(0);
        TreeGame Bt(2);
        Bt.addEdge(0, 1);                       // a single edge
        Bt.solve(0);
        cout << "  path of 2 edges: g = " << A.g[0] << "\n";
        cout << "  single edge    : g = " << Bt.g[0] << "\n";
        int tot = A.g[0] ^ Bt.g[0];
        cout << "  together       : " << A.g[0] << " ^ " << Bt.g[0] << " = " << tot
             << " -> first player " << (tot ? "WINS" : "LOSES") << "\n";
    }

    return 0;
}
