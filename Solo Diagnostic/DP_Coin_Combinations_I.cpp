/*
 * Problem : Coin Combinations I
 * Link    : https://cses.fi/problemset/task/1635
 * Block   : DP diagnostic (Block B)
 * Budget  : 30 min. Read 10 min -> write Restated. No idea at 30 min -> log it.
 * Rules   : max 2 submits; after a WA, trace by hand first.
 *
 * Restated:
 * State   : dp[s] = number of ordered ways to make sum s
 * Start   :
 * End     :
 * Minutes :
 * Verdict : TLE
 * Blocker :
 * So let's give it a try,
 * 9 from 2,3,5
 *  522,252,225,333,2223,2232,2322,3222
 * group by the last like dice comb
 * (522,252,2232,2322,3222),(225),(333,2223)
 * (52,25,223,232,322),(22),(33,222)
 *  7 , 4 ,6
 * it is actually how can you compute 
 * n - every one of them
 * 9 - 2 = 7, 9 - 5= 4, 9-3 = 6 
* 7 from 2 3 5
    * 52 25 223 232 322
    * (52,232,322),(25),(223)
    * 5,23,32 | 2 | 22
    * 5 , 2 ,4
        * 5 from 2 3 5 
            * 23 32 5
                * 2 from 2 3 5 = 1
                * 3 from 2 3 5 = 1
                * 5 from 2 3 5 = 1
            * 3
        * 4 from 2 3 5
        * 22 
        * 1
 * I got an TLE, I think I need an early stop
 * noo, I need to save every one I calulate into an array
 * added a map but still got an tle
 * 
 * 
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
    long long n;cin>>n;long long x;cin>>x;
    vector<long long>arr;
    
    for (long long i = 0; i < n; i++)
    {
        long long t;cin>>t;arr.push_back(t);
    }
    for (long long s = 1; s < x; s++) dp(s, arr);   // fill the memo from small to large
    cout << dp(x, arr) % mod << endl;
    return 0;
}