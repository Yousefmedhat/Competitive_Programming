/*
 * Problem : Book Shop
 * Link    : https://cses.fi/problemset/task/1158
 * Block   : DP diagnostic (Block B)
 * Budget  : 30 min. Read 10 min -> write Restated. No idea at 30 min -> log it.
 * Rules   : max 2 submits; after a WA, trace by hand first.
 *
 * Restated:
 * State   : dp[...] = ?  (write this BEFORE coding)
 * Start   :
 * End     :
 * Minutes :
 * Verdict : got a TLE,
 * Blocker :
 * 4 10
 * 4 8 5 3
 * 5 12 8 1
 * this is DP problem, I think It's related to the coin ones so let's try the same approach
 * let's start with a book then find the from that book what can we buy and stop when we exceed x
 * it is possible based on the constrains, although I feel this is more like Greedy not DP
 * 4 8 5 3
    * 4
        * rest is 6
            * 5 or 3
            * 5
            * total 8 + 5 = 13
            * 3
            * total 1 + 5 = 6
    * 8
        * total 12
    * 5
        * the same with 4 which is 13
        * with 3
        * 1 + 8 = 9
 * where dp comes I think with that you go one way like coin II
 * I think It's the same as coin II
 * let's give it a try
 * 
 */
#include <bits/stdc++.h>
using namespace std;

void dp(int x,vector<int> & arr,int idx,int csum,int&max,int cpages,vector<int> & pages,vector<int>&m){
    for(int i = idx;i < arr.size();i++){
        if (csum + arr[i] > x )continue;
            m[csum + arr[i]] = m[csum + arr[i]] > (cpages + pages[i])?m[csum + arr[i]]:cpages + pages[i];
            max = max > m[csum + arr[i]]? max:m[csum + arr[i]];
            // for(auto i:m)
            // cout << i << " ";cout <<endl;
            dp(x,arr,i + 1,csum + arr[i],max,cpages + pages[i],pages,m);
    }
    return;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;cin>>n;int x;cin>>x;
    vector<int> m(x+1,0);
    vector<int> prices;
    vector<int> pages;
    for (int i = 0; i < n; i++)
    {
        int t;cin>>t;prices.push_back(t);
    }
    for (int i = 0; i < n; i++)
    {
        int t;cin>>t;pages.push_back(t);
    }
    int max = 0;
    dp(x,prices,0,0,max,0,pages,m);
    // for(auto i:m)
    // cout << i << " ";cout <<endl;
    cout << max << endl;
    
    return 0;
}
