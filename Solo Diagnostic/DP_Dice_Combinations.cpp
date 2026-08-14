/*
 * Problem : Dice Combinations
 * Link    : https://cses.fi/problemset/task/1633
 * Block   : DP diagnostic (Block B)
 * Budget  : 30 min. Read 10 min -> write Restated. No idea at 30 min -> log it.
 * Rules   : max 2 submits; after a WA, trace by hand first.
 *
 * Restated:
 * State   : dp[...] = ?  (write this BEFORE coding)
 * Start   :
 * End     :
 * Minutes :
 * Verdict : AC / WA / TLE / no idea
 * Blocker :
 */
#include <bits/stdc++.h>
using namespace std;
long long  mod = 1e9 + 7;

vector<long long> m(10e6,-1);

long long dp(long long x, vector<long long> &arr){
    long long ans = 0;
    if (m[x] !=-1) return m[x];
    for(auto i:arr){
        if(i > x)continue;
        if(x == i){
            ans++;
            continue;
        }
        ans += m[x - i];;
    }
    m[x] = ans % mod;
    return ans % mod;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;cin>>n;
    vector<long long>arr = {1,2,3,4,5,6};
    
    
    for (long long s = 1; s < n; s++) dp(s, arr);   // fill the memo from small to large
    cout << dp(n, arr) % mod << endl;
    return 0;
}