/*
 * Problem : Subordinates
 * Link    : https://cses.fi/problemset/task/1674
 * Block   : Graphs diagnostic (Block C). TRUE evaluation: no hints until the 30 min cutoff.
 * Budget  : 30 min. Read 10 min -> write Restated. No idea at 30 min -> skip it.
 * Rules   : max 2 submits; run the samples first.
 *
 * Restated:
 *
 * Start   :
 * End     :
 * Minutes :
 * Verdict : AC / WA / TLE / no idea
 * Blocker :
 *  15 + 49 = 64
 * 15 + 24 = 39
 * 
 * 
 */
#include <bits/stdc++.h>
using namespace std;
    vector <vector<int>> m(1e6);

int bfs(int idx){
    int sum = 0;
    for(auto i: m[idx]){
        if(m[i].size() ==0)return 0;
        sum += bfs(i) + 1;
    }
    return sum;
}

int main (int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;cin>>n;
    vector<int>arr;
    for (int i = 0; i < n -1; i++)
    {
        int t;cin>>t;
        arr.push_back(t);
    }
    for(auto i:arr){
        m[i-1].push_back(i);
    }
    cout << bfs(0) << " ";
    for(auto i:arr){
        cout << bfs(i)  << " ";
    }
    return 0;
}
