/*
 * Problem : Apartments
 * Link    : https://cses.fi/problemset/task/1084
 * Block   : Basics (45 min total)
 * Budget  : ~15 min. No idea after 15 min -> skip, log "no idea".
 *
 * Start   :8:08
 * End     :8:24
 * Minutes : 16
 * Verdict : AC first try
 * Blocker :
 * 
 * my first intution is that I need to sort both, and start matching, but the question that is still open is how to match?
 * assume I got 
 * 10 20 30 ap
 * 10 15 15 20 30
 * the answer is 3
 * but if 
 * 20 30 40
 * 15 25 35, k = 5
 * if you gave the 20m to the 25 and the 30m  to the 35 you are losing a client
 * so you got to give the 20 to the 15, my first guess is two pointers, but what if 
 * 20 60 70
 * 20 25 30 40 50 60 , okay still valid, let's try it
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m,k;
    cin>>n>>m>>k;
    vector<int> ap,per;
    for (int i = 0; i < n; i++)
    {
        int app;
        cin >>app;
        ap.push_back(app);
    }
    for (int i = 0; i < m; i++)
    {
        int pers;
        cin >>pers;
        per.push_back(pers);
    }
    sort(ap.begin(),ap.end());
    sort(per.begin(),per.end());
    int perpoint = 0,appoint = 0;
    int matched = 0;
    while(perpoint < per.size() && appoint < ap.size()){
        if(abs(per[perpoint] - ap[appoint]) <= k){
            matched++;
            perpoint++;appoint++;
        }
        else if(per[perpoint] < ap[appoint]){
            perpoint++;
        }
        else{
            appoint++;
        }
    }
    cout << matched << endl;
    
    
    return 0;
}
