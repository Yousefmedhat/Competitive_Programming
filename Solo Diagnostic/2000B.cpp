#include <bits/stdc++.h>
using namespace std;
 // I know this is the brute force(stupid) solution and the smarter way is to save max and min and compare with the new number, it took me more that 30 minutes and one wa but my mind is warming up
int main(){
    int t;cin>>t;
    while(t--){
        int n;cin>>n;
        vector <int> arr;
        vector <int> bulbs(2e5,0);
        int x = 0;
        while(n--){
            int temp;cin>>temp;arr.push_back(temp);
        }
        bulbs[arr[0]] = 1;
        // cout << endl;
        for (int i = 1; i < arr.size(); i++)
        {
            // cout << arr[i] << " "; 
            if(bulbs[arr[i] - 1]){
                bulbs[arr[i]] = 1;
            }
            else if(bulbs[arr[i] + 1 ]){
                bulbs[arr[i]] = 1;
            }
            else {
                cout << "no\n";x = 1;break;
            }
        }
        if(!x)
        cout << "yes\n";
    }
        
}