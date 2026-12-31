
//brute force DFS solution
#include<bits/stdc++.h>
using namespace std;

void solve() {
	int n;
	cin>> n;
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

	int best = n;
	int answer = 0;

	// Try every vertex as the bird's position
	for (int root = 0; root < n; root++) {

		vector<int> parent(n, -1);
		vector<int> order;

		order.push_back(root);
		for (int i = 0; i < order.size(); i++) {

			int u = order[i];
			for (int v : adj[u]) {
				if (v == parent[u]) continue;

				parent[v] = u;
				order.push_back(v);
			}
		}
		vector<bool> canDelete(n, false);
        int deleted =0 ;
		// Process children before parents
		for (int i = n - 1; i >= 1; i--) {

			int u = order[i];
			int p = parent[u];

			bool ok = (a[u] < a[p]);

			// Every child must be deletable
			for (int v : adj[u]) {
				if (parent[v] == u && !canDelete[v]) {
					ok = false;
				}
			}

			canDelete[u] = ok;

			if (ok) deleted++;
		}

		int remaining = n - deleted;

		if (remaining < best) {
			best = remaining;
			answer = 1;
		}
		else if (remaining == best) {
			answer++;
		}
	}

	cout << answer << '\n';
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t--) {
		solve();
	}
}