/*
 * Problem : Factory Machines
 * Link    : https://cses.fi/problemset/task/1620
 * Block   : Basics (45 min total)
 * Budget  : ~15 min. No idea after 15 min -> skip, log "no idea".
 *
 * Start   : 8:29
 * End     : 8:38
 * Minutes :
 * Verdict : AC after upsolve (10 submissions)
 * Blocker : I don't know how to deal with the minutes here, if I have mabye 30 minutes I may give it a try but I'm short on time, skipping
 *   didn't recognize binary search on the answer; searched for == instead of first-true.
 * so this looks long longeristing, the best solution is to run them all at the same time and when one finishes it starts again
 * but the question is how much time does that take? // I know in some cases it's simpler not to turn them all on but this is how I think
 * so in the example
 * 2 3 5
 * of course you are gonna sort, but
 * we may start with how much the first one takes
 * 2 * 7 = 14
 * if 14 > than the second it should join
 * 2 + 3 ? 0 1 2 3 3 5 5 6 7 ->9
 * but I don't know how to calculate it with and equation
 * Flip the question: if you are GIVEN a time T, how many products can all machines make together by then?
 * this is fairly simple, at with time t each machine makes t/i products
 * I saw binary search somewhere in claude's message, so I guess I'm gonna binary search t and calculate 
 *  
 */

#include <bits/stdc++.h>
using namespace std;

long long calc(vector <long long> arr,long long t){
    long long sum = 0;
    for(auto i :arr){
        sum += t/i;
    }
    return sum;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;cin>>n;
    long long q;cin>>q;
    vector <long long> arr;
    for (long long i = 0; i < n; i++)
    {
        long long temp;cin>>temp;arr.push_back(temp);
    }
    sort(arr.begin(),arr.end());
    long long hi,lo,t;
    hi = arr[0] * q;
    lo = 0;
    //  
    while(hi- lo >1){
        long long mid = lo + (hi - lo )/2;
        if(calc(arr,mid) >= q) hi = mid;
        else lo = mid;
    }
    cout << hi;

    return 0;
}
