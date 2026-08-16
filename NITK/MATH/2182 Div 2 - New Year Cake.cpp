
#include <iostream>
using namespace std;

void fun() {
	int a,b;
	cin>>a>>b;
	int layers = 0;
	long long current_size = 1;
	auto solve = [](long long w, long long d) {
		int count = 0;
		long long size = 1;
		while (true) {
			if (count % 2 == 0) {
				if (w >= size) {
					w -= size;
				} else {
					break;
				}
			} else {
				if (d >= size) {
					d -= size;
				} else {
					break;
				}
			}
			count++;
			size *= 2;
		}
		return count;
	};
	int option1 = solve(a, b);
	int option2 = solve(b, a);

	cout << max(option1, option2) << "\n";

}

int main()
{
	int t;
	cin>>t;
	while(t--) {
		fun();
	}

	return 0;
}