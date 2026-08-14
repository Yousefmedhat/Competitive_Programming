/*
5
1111
    1100 + 11
    1010 + 101
12

55
    50 + 5 
999999999999999999

111111111
1000000000000000000

-- ! %2? 0
the number must be palindrome // not palindrome repeating 
my guess is it's log2 for the length let's try it
this was a wrong guess
what about %4
1111
11 101

11111111
1111 1111
1010101 10101010
999999999999999999 18 this must be even
90909090909090909 17 
999000999000999 15 
999999999 9
12341234

12340000 1234
12121212
111111
111 111000
10101 +  101010
after +30 minutes my best guess is that if the 2 halfs are equal there is 1
and the other answers come from cropping into odd sized strings and adding 0 after each
11111111
*/
// I got this function from AI, I wrote it myself before but I forgot it
long long power(int i){
    long long power_of_ten = 1;
long long base = 10;
int exp = i;

while (exp > 0) {
    if (exp % 2 == 1) power_of_ten *= base;
    base *= base;
    exp /= 2;
}

long long result = power_of_ten + 1; // Correctly computes 10^i + 1
return result;
}

#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;cin>>t;
    while(t--){
        long long n;cin>>n;
        vector <long long>ans;
        int x = 0;
        for (int i = 18; i >= 1; i--)
        {
            // cout << power(i) << " " << n/power(i) << endl;
            if(n >= power(i) && n%power(i) == 0) {x++;ans.push_back(n/power(i));};
            // 1111 % 10 ^1 + 1, 1111 %11 =0 x = n / 11
        }
        cout << x << endl;
        for(auto i: ans) cout << i << " ";if (x)cout << endl;
        
    }
}