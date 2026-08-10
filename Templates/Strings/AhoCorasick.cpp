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
        int child[26];
        int fail, out;
        int isEnd;
        Node() {
            fill(child, child + 26, -1);
            fail = out = isEnd = 0;
        }
    };

    vector<Node> t;

    AhoCorasick() {
        t.push_back(Node()); // root = node 0
    }

    // insert pattern, returns its node index
    int insert(string& s) {
        int cur = 0;
        for (auto c : s) {
            int idx = c - 'a';
            if (t[cur].child[idx] == -1) {
                t[cur].child[idx] = t.size();
                t.push_back(Node());
            }
            cur = t[cur].child[idx];
        }
        t[cur].isEnd++;
        return cur;
    }

    // call after all inserts
    void build() {
        queue<int> q;
        // root's children: fail -> root
        for (int c = 0; c < 26; c++) {
            if (t[0].child[c] == -1)
                t[0].child[c] = 0; // missing -> loop to root
            else {
                t[t[0].child[c]].fail = 0;
                q.push(t[0].child[c]);
            }
        }
        while (!q.empty()) {
            int v = q.front(); q.pop();
            // output link: nearest fail-ancestor that is a word end
            t[v].out = t[t[v].fail].isEnd ? t[v].fail : t[t[v].fail].out;
            for (int c = 0; c < 26; c++) {
                if (t[v].child[c] == -1)
                    // no edge: follow fail's transition
                    t[v].child[c] = t[t[v].fail].child[c];
                else {
                    t[t[v].child[c]].fail = t[t[v].fail].child[c];
                    q.push(t[v].child[c]);
                }
            }
        }
    }

    // scan text, returns frequency of each node (how many times text lands on it)
    vector<int> search(string& text) {
        vector<int> cnt(t.size(), 0);
        int cur = 0;
        for (auto c : text) {
            cur = t[cur].child[c - 'a'];
            cnt[cur]++;
        }
        return cnt;
    }

    // propagate counts up fail links (call after search)
    // after this, cnt[v] = number of times pattern ending at v occurs in text
    void propagate(vector<int>& cnt) {
        // process in reverse BFS order (children before parents)
        for (int v = t.size() - 1; v >= 1; v--)
            cnt[t[v].fail] += cnt[v];
    }
};

signed main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int k;
    string text;
    cin >> text >> k;

    AhoCorasick ac;
    vector<int> patternNode(k);
    vector<string> patterns(k);

    for (int i = 0; i < k; i++) {
        cin >> patterns[i];
        patternNode[i] = ac.insert(patterns[i]);
    }
    
    ac.build();

    vector<int> cnt = ac.search(text);
    ac.propagate(cnt);

    // Example: print occurrence count of each pattern
    for (int i = 0; i < k; i++)
        cout << patterns[i] << ": " << cnt[patternNode[i]] << "\n";

    return 0;
}