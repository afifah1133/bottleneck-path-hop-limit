#include <bits/stdc++.h>
using namespace std;

// Bellman-Ford style DP over the number of edges used.
// best[v] = minimum possible maximum edge weight on a walk 1 -> v using at most k edges.
// Complexity O(L * M). Only meant for small inputs.
int main() {
    int n, m, L;
    if (scanf("%d %d %d", &n, &m, &L) < 0) return 1;
    vector<int> u(m), v(m), w(m);
    for (int i = 0; i < m; i++) { if (scanf("%d %d %d", &u[i], &v[i], &w[i]) < 0) return 1; }
    const long long INF = (long long)4e18;
    vector<long long> best(n + 1, INF);
    best[1] = 0;
    for (int step = 0; step < L; step++) {
        vector<long long> nxt = best;
        for (int i = 0; i < m; i++) {
            if (best[u[i]] != INF) nxt[v[i]] = min(nxt[v[i]], max(best[u[i]], (long long)w[i]));
            if (best[v[i]] != INF) nxt[u[i]] = min(nxt[u[i]], max(best[v[i]], (long long)w[i]));
        }
        best = nxt;
    }
    if (best[n] == INF) puts("-1");
    else printf("%lld\n", best[n]);
    return 0;
}
