#include <bits/stdc++.h>
using namespace std;
// one wa and took me around 10 minutes
int main(){
    int t;cin >>t;
    while(t--){
        int n;cin>>n;
        vector <string> hashit;
        for(int i = 0;i < n;i++){
            string hash;cin >> hash;
            hashit.push_back(hash);
        }
        for (int i = hashit.size() - 1;i >=0;i--){
            for(int k = 0;k < hashit[i].size();k++){
                if(hashit[i][k] == '#')cout <<k +1 << ' ';
            }
        }
        cout << endl;
    }
    return 0;
}