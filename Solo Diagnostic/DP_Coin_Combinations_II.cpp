/*
 * Problem : Coin Combinations II
 * Link    : https://cses.fi/problemset/task/1636
 * Block   : DP diagnostic (Block B)
 * Budget  : 30 min. Read 10 min -> write Restated. No idea at 30 min -> log it.
 * Rules   : max 2 submits; after a WA, trace by hand first.
 *
 * Restated: how many ways can you get a number from sum of n
 * State   : dp[...] = ?  (write this BEFORE coding)
 * Start   :
 * End     :
 * Minutes :
 * Verdict : 1 WA
 * Blocker :
 * 
 * lets start with 9
 * 9 from 2 3 5
 * 3222 , 225, 333
 * it is basically the same old problem but you treat 21 an 12 as one answer
 * how?
 * 3222 225 333
 * 7 4 6
    * 7
        * 223 25
        * 4 2
        * 22 2
    * 4
        * 22
        * 2
    * 6 
        * 222 33
        * 4 3
    * 
 * my guess is that every one is visited once, if twice don't add it 
 * the last pass we should zero every cell after we visit it
 */
#include <bits/stdc++.h>
using namespace std;
const int  mod = 1e9 + 7;

// long long dp(long long x, vector<long long> &arr){
//     long long ans = 0;
    
//     if (m[x] !=-1) return m[x];
//     for(auto s:arr){
//         for (int i = 1; i <= x; i++)
//         {
//             m[i] += (s<=i? m[i - s]:0) % mod;
//         }
        
//     }
//     return ans % mod;
// }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;cin>>n;long long x;cin>>x;
    vector<long long> m(x + 1 ,0);
    vector<long long>arr;
    m[0] = 1;
    for (long long i = 0; i < n; i++)
    {
        long long t;cin>>t;arr.push_back(t);
    }
    // for (long long s = 1; s < x; s++) dp(s, arr);   // fill the memo from small to large
    for(auto s:arr){
        for (int i = s; i <= x; i++)
        {
            m[i] += (s<=i? m[i - s]:0) % mod;
        }
        
    }
    cout << m[x] % mod << endl;
    return 0;

}