#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int LIM = 200000;
    vector<bool> isPrime(LIM + 1, true);
    isPrime[0] = isPrime[1] = false;
    // Sieve of Eratosthenes ancient method
    for (int i = 2; i * i <= LIM; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= LIM; j += i) {
                isPrime[j] = false;
            }
        }
    }

    vector<int> primes;
    for (int i = 2; i <= LIM; ++i) {
        if (isPrime[i]) primes.push_back(i);
    }

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        for (int i = 0; i < n; ++i) {
            int a;
            cin >> a;

            int p = *lower_bound(primes.begin(), primes.end(), a);
            cout << p << (i + 1 == n ? '\n' : ' ');
        }
    }

    return 0;
}