/*
 * Problem : Array Division
 * Link    : https://cses.fi/problemset/task/1085
 * Drill   : Binary search on the answer (follow-up to Factory Machines)
 * Budget  : 30 min. Read 10 min -> write Restated. No idea at 30 min -> log it.
 * Rules   : invariant comment BEFORE the loop. Max 2 submits; after a WA, find the case on paper.
 *
 * Restated  : find if an array can be splitted into k number of arrays where the max sum of them is x. try to make x as low as possible
 * Invariant : check(hi) = 1, check(lo) = false,
 * Start     : 12:
 * End       : 1:
 * Minutes   : 60
 * Submits   : 5, 4 WA
 * Verdict   : AC
 * Blocker   : I couldn't wrap my mind around where I should split, tried to choose the split directly instead of fixing X first
 * knowing that k<=n, so if I can split in x pieces, if x <= k, so it works ! 
 * this where the greedy comes, let's find the least number of splits that work if it's valid then this is a solution
 */
#include <bits/stdc++.h>
using namespace std;

long long check(vector<long long>&arr,long long x,long long chunk) {
    long long chunks = 1;
    long long sum = 0;

    for (long long i = 0; i < arr.size(); i++)
    {
        if(arr[i] > x)return 0;
        if(sum + arr[i] > x){sum = arr[i];chunks++;}
        else sum += arr[i];
    }
    return chunks <= chunk;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;cin>>n;
    long long k;cin>>k;
    vector <long long> arr;
    long long sum = 0;
    for (long long i = 0; i < n; i++)
    {
        long long te;cin>>te;arr.push_back(te);
        sum+=te;
    }
    long long hi = sum,lo = 0;
    while( hi - lo >1){
       long long mid = lo + (hi - lo) /2;
        if(check(arr,mid,k)){hi = mid;}
        else lo = mid;
    }
    cout << hi;
    return 0;
}
