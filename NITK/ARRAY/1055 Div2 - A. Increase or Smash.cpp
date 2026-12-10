#include <bits/stdc++.h>
using namespace std;


void funt() {
	int size;
	cin>>size;
	set<int> unique_elements;

	for(int i = 0; i < size; i++) {
		int val;
		cin >> val;
		unique_elements.insert(val);
	}

	int ans = 2 * unique_elements.size() - 1;
	cout << ans << "\n";
}
int main()
{
	int t;
	cin>>t;
	while(t--) {
		funt();
	}

	return 0;
}