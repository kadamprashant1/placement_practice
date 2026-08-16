
#include <bits/stdc++.h>
using namespace std;


void funct() {
	string tem_string;
	for (int i = 0; i < 18; i++)
		tem_string += "Yes";

	string t;
	cin >> t;

	if (tem_string.find(t) != string::npos)
		cout << "Yes\n";
	else
		cout << "No\n";
}

int main()
{
	int c;
	cin>> c;
	while(c--) {
		funct();
	}

	return 0;
}