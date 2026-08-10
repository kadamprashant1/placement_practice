#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;

int funt(long long a, long long b) {
	return min(2LL, a - 1) * b;
}
int main()
{
	int pass;
	cin>>pass;
	while(pass--) {
		int a, b;
		cin >> a >> b;
		cout<<funt(a,b)<<"\n";
	}

	return 0;
}