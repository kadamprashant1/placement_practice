// optimized Rerooting DP
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<vector<int>> adj(n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Build a tree rooted at vertex 0
    vector<int> parent(n, -1);
    vector<int> order = {0};

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];

        for (int v : adj[u]) {
            if (v == parent[u]) continue;

            parent[v] = u;
            order.push_back(v);
        }
    }

    // down[u] = good(u, parent[u])
    // up[u]   = good(parent[u], u)

    vector<int> down(n, 0);
    vector<int> up(n, 0);

    // PASS 1: Bottom-up DP
    for (int i = n - 1; i >= 1; i--) {

        int u = order[i];
        int p = parent[u];

        bool ok = (a[u] < a[p]);

        for (int v : adj[u]) {
            if (parent[v] == u && !down[v]) {
                ok = false;
            }
        }

        down[u] = ok;
    }

    // PASS 2: Top-down DP
    for (int u : order) {

        // Count false incoming messages
        int bad = 0;

        // Message coming from parent
        if (parent[u] != -1 && !up[u]) {
            bad++;
        }

        // Messages coming from children
        for (int v : adj[u]) {
            if (parent[v] == u && !down[v]) {
                bad++;
            }
        }

        // Calculate message from u to each child
        for (int v : adj[u]) {

            if (parent[v] != u) continue;

            int badExceptChild = bad - (!down[v]);

            up[v] = (a[u] < a[v] &&
                     badExceptChild == 0);
        }
    }

    // Number of deletable vertices when root = 0
    vector<int> D(n, 0);

    for (int u = 1; u < n; u++) {
        D[0] += down[u];
    }

    // REROOTING DP
    for (int u : order) {

        for (int v : adj[u]) {

            if (parent[v] != u) continue;

            D[v] = D[u] - down[v] + up[v];
        }
    }

    // Maximize number of deletions
    int best = *max_element(D.begin(), D.end());

    int answer = 0;

    for (int u = 0; u < n; u++) {
        if (D[u] == best) {
            answer++;
        }
    }

    cout << answer << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
