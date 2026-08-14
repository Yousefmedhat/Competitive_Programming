#include <bits/stdc++.h>
using namespace std;
// this one I got exactly in 10 minutes
int main(){
    int t;cin>>t;
    while(t--){
        int n;cin >> n;
        int a,b,c;cin >> a >> b >> c;
        int sum = a + b + c;
        int bef = n/sum;
        int rem = n - bef*sum;
        if(rem == 0) cout << bef*3 << endl;
        else if(rem <= a) cout << bef*3 + 1 << endl;
        else if(rem <= a + b) cout << bef*3 + 2<< endl;
        else cout << bef*3  + 3 << endl;
    }
}