#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define endl "\n"
#define int long long
#define all(bb) bb.begin(), bb.end()
#define print(v) for (auto &a : v){cout << a << " ";}cout << "\n";
#define vscan(v) for (int i = 0; i < v.size(); i++){cin >> v[i];}
const long long mod = 1e9+7;
long long fp(int x,int p){
    long long ans = 1;
    while(p>0){
        if(p&1){
            ans *=x;
            ans %=mod;
        }
        x *=x;
        x %=mod;
        p>>=1;
    }
    return ans;
}
signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t;cin>>t;
    while(t--){
        int a,b;
        cin>>a>>b;
        cout << fp(a,b) << endl;
    }
}