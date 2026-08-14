/*
 * Problem : Sum of Two Values
 * Link    : https://cses.fi/problemset/task/1640
 * Block   : Basics (45 min total)
 * Budget  : ~15 min. No idea after 15 min -> skip, log "no idea".
 *
 * Start   :8:40
 * End     :9;05
 * Minutes :25
 * Verdict : AC / WA / TLE / no idea
 * Blocker :
 * I know this isn't the best solution but I'm gonna sort and start from the smallest and then search for the x- i and iterate, I may get a TLE
 * TLE as expected when I didn't sort, the problem with sorting is that you lose the idx of the number
 * so I need either sort and keep the idx somewhere or just think of a smarter solution 
 * a better solution is to traverse one time, and save each possible pair, and when you find the second number print the pair.
 * it needs a map I guess,
 * yeah I still got it ;)
 */
#include <bits/stdc++.h>
using namespace std;

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int n;cin>>n;
//     int x;cin>>x;
//     vector<int> arr;
//     for (int i = 0; i < n; i++)
//     {
//         int in;cin>>in;
//         arr.push_back(in);
//     }
//     // sort(arr.begin(),arr.end());
//     int i = 0;
//     while(arr[i] < x && i < n){
//         int target = x - arr[i];
//         for (int j = i + 1; j < n; j++)
//         {
//             if(arr[j] == target){
//                 cout << i+ 1<< " "<< j + 1 << endl;
//                 return 0;
//             }
//             // else if(arr[j] > target){
//             //     break;
//             // }
//         }
//         i++;
//     }
//     cout << "IMPOSSIBLE" << endl;
//     return 0;
// }

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;cin>>n;
    int x;cin>>x;
    vector<int> arr;
    for (int i = 0; i < n; i++)
    {
        int in;cin>>in;
        arr.push_back(in);
    }
    map <int,int>m;
    // sort(arr.begin(),arr.end());
    for (int i = 0; i < n; i++)
    {
        if(arr[i] >= x) continue; 
        if(m[x - arr[i]] >0){
            cout << m[x- arr[i]] << " " << i + 1 << endl; 
            return 0;
        }
        else{
            m[arr[i]] = i + 1;
        }
    }
    
    
    cout << "IMPOSSIBLE" << endl;
    return 0;
}
