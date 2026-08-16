 #include <bits/stdc++.h>
using namespace std;

void funt(){
    int size;
    cin>>size;
    long long sum=0;
    for(int i=0;i<size;i++){
        int temp;
        cin>>temp;
        sum+= temp;
    }
    if(sum %2 ==0) cout<<"YES\n";
    else cout<<"NO\n";
    
}
 
 
int main()
{
    int t;
    cin>>t;
    while(t--){
        funt();
    }
 
    return 0;
}