#include <iostream>
using namespace std;
 
void fun() {
	long long n,m,p,q;
	cin>>n>>m>>p>>q;
	if(n%p== 0) {
		if((n/p) *q == m) {
			cout<<"YES\n";
		}
		else {
			cout<<"NO\n";
		}
    return;
	}
	cout<<"YES\n";
}
 
 
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
	int t;
	cin>>t;
	while(t--) {
		fun();
	}
 
	return 0;
}