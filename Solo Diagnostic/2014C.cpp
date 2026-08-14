/*
x + i > (x + sum)/n
x + 2i > sum
x > sum - 2i
1 3 20
x > 24- 2* 20
1 2 3 4
x > 10 - 8
okay looks like I got it wrong,
robin hood appears when more than n/2 are unhappy, 
unhappy when the number is less than avg/2
so I want index n/2 if even and n/2 + 1 if odd to be less than (sum + x) / 2n 
i < (x + sum ) /2n -> 2n * i - sum < x
1 2 3 4
2*4*3 - 10 -> 14 so x > 14, x =15 ! gotcha!!
// I left this for a week then solved it in minutes,so it's basically easy and I got the idea in little time, one WA cause long long 
*/
#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main(){
    ll t; cin>>t;
    while(t--){
        ll n;cin>>n;
        vector<ll>arr;
        ll sum = 0;
        for (ll i = 0; i < n; i++)
        {
            ll temp;
            cin>>temp;
            arr.push_back(temp);
            sum += arr[i];
        }
        sort(arr.begin(),arr.end());
        ll idx = arr.size() / 2;
        if (n < 3) {cout << -1 << endl; continue;}
        ll mid = arr[idx];
        ll x = floor(2*n*mid - sum*1.0) == (2*n*mid - sum*1.0) ? 2*n*mid - sum*1.0 + 1: 2*n*mid - sum*1.0;
        x <= 0? x = 0: x;
        cout << x<< endl;
    }
}
