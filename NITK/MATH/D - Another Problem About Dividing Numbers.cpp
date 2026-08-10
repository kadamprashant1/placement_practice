#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;

//contest/1538 codeforces

int countPrimeFactors(int num) {
	int count =0;
	for(int i=2; i*i<=num; i++) {
		while(num%i ==0) {
			count++;
			num/=i;
		}
	}
	if(num>1) count++;
	return count;
}
string funt(int a, int b, int c) {
	int maxMove = countPrimeFactors(a) + countPrimeFactors(b);
	if(c > maxMove) {
		return "NO";
	}
	if(c==1) {
		if(a!= b && (a%b == 0 || b%a ==0)) {
			return "YES";
		} else {
			return "NO";
		}
	}
	return "YES";
}
int main()
{
	int pass;
	cin>>pass;
	while(pass--) {
		int a, b,c;
		cin >> a >> b >> c;
		cout<<funt(a,b,c)<<"\n";
	}

	return 0;
}