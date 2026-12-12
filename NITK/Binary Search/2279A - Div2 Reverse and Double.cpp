//Brute force O(n^3)

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);

    for (auto &x : a)
        cin >> x;

    // Option: perform no operation
    ll ans = 0;

    for (int i = 0; i < n - 1; i++) {
        ans = max(ans, abs(a[i] - a[i + 1]));
    }

    // Try every subarray [l, r]
    for (int l = 0; l < n; l++) {
        for (int r = l; r < n; r++) {

            vector<ll> b = a;

            // Reverse and double selected subarray
            for (int i = l; i <= r; i++) {
                b[i] = 2 * a[l + r - i];
            }

            // Calculate maximum adjacent difference
            ll mx = 0;

            for (int i = 0; i < n - 1; i++) {
                mx = max(mx, abs(b[i] - b[i + 1]));
            }

            ans = min(ans, mx);
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}

// slightly optimized O(N^2)

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);

    for (auto &x : a)
        cin >> x;

    vector<ll> d(n - 1);

    for (int i = 0; i < n - 1; i++) {
        d[i] = abs(a[i] - a[i + 1]);
    }

    // Prefix maximum
    vector<ll> pref(n - 1);

    pref[0] = d[0];

    for (int i = 1; i < n - 1; i++) {
        pref[i] = max(pref[i - 1], d[i]);
    }

    // Suffix maximum
    vector<ll> suff(n - 1);

    suff[n - 2] = d[n - 2];

    for (int i = n - 3; i >= 0; i--) {
        suff[i] = max(suff[i + 1], d[i]);
    }

    // Doing nothing
    ll ans = pref[n - 2];

    // Try every subarray
    for (int l = 0; l < n; l++) {

        ll inside = 0;

        for (int r = l; r < n; r++) {

            // Internal differences
            if (r > l) {
                inside = max(inside, d[r - 1]);
            }

            ll cur = 2 * inside;

            // Unchanged left differences
            if (l >= 2) {
                cur = max(cur, pref[l - 2]);
            }

            // Unchanged right differences
            if (r + 1 < n - 1) {
                cur = max(cur, suff[r + 1]);
            }

            // New left boundary
            if (l > 0) {
                cur = max(cur, abs(a[l - 1] - 2 * a[r]));
            }

            // New right boundary
            if (r < n - 1) {
                cur = max(cur, abs(2 * a[l] - a[r + 1]));
            }

            ans = min(ans, cur);
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}

// Optimized solution O(nlogM)

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n;
vector<ll> a, d;

bool check(ll X) {
    vector<int> bad;
    for (int i = 0; i + 1 < n; i++) {
        if (d[i] > X) {
            bad.push_back(i);
            if (bad.size() > 2) return false;
        }
    }
    if (bad.empty()) return true;
    if (bad.size() == 2) {
        int l = bad[0] + 1, r = bad[1];
        for (int i = l; i < r; i++) if (2 * d[i] > X) return false;
        if (llabs(a[l - 1] - 2 * a[r]) > X) return false;
        if (r < n - 1 && llabs(2 * a[l] - a[r + 1]) > X) return false;
        return true;
    }
    int p = bad[0];
    // sub-case A: l = p+1
    {
        int l = p + 1;
        for (int r = l; r < n; r++) {
            if (llabs(a[p] - 2 * a[r]) <= X &&
                (r == n - 1 || llabs(2 * a[l] - a[r + 1]) <= X))
                return true;
            if (r == n - 1) break;
            if (2 * d[r] > X) break;
        }
    }
    // sub-case B: r = p
    {
        int r = p;
        for (int l = r; l >= 0; l--) {
            if ((l == 0 || llabs(a[l - 1] - 2 * a[r]) <= X) && llabs(2 * a[l] - a[r + 1]) <= X)
                return true;
            if (l == 0) break;
            if (2 * d[l - 1] > X) break;
        }
    }
    return false;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        scanf("%d", &n);
        a.assign(n, 0);// original array
        d.assign(max(0, n - 1), 0);//difference array
        for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
        
        ll hi = 0;
        for (int i = 0; i + 1 < n; i++) {
            d[i] = llabs(a[i] - a[i + 1]);
            hi = max(hi, d[i]);
        }
        
        ll lo = 0;
        while (lo < hi) {
            ll mid = (lo + hi) / 2;
            if (check(mid)) hi = mid;
            else lo = mid + 1;
        }
        printf("%lld\n", lo);
    }
    return 0;
}