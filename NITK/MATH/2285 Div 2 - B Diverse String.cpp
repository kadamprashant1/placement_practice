#include <bits/stdc++.h>
using namespace std;

void helper(int size, int toggle,string s){
    int zeros = 0, ones = 0;

    for (char c : s) {
        if (c == '0') zeros++;
        else ones++;
    }

    if (zeros >= ones) {
        int change = min(toggle, ones);
        zeros += change;
        ones -= change;
    }
    else {
        int change = min(toggle, zeros);
        ones += change;
        zeros -= change;
    }

    long long ans = 1LL +
        (1LL * zeros * (zeros + 1)) / 2 +
        (1LL * ones * (ones + 1)) / 2;

   cout<<ans<<endl;
}   
int main()
{
    int n;
    cin>>n;
    for(int i=0;i<n;i++){
        int size, toggle;
        cin>>size;
        cin>>toggle;
        string s;
        cin>>s;
        helper(size, toggle, s);
    }

    return 0;
}