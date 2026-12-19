#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// usage: generator mode seed n m wmax [L]
// modes: 0 random, 1 light chain + heavy noise, 2 disconnected, 3 equal weights,
//        4 hop/weight tradeoff routes, 5 star around a hub, 6 L = 1
int main(int argc, char **argv) {
    if (argc < 6) {
        fprintf(stderr, "usage: generator mode seed n m wmax [L]\n");
        return 1;
    }
    int mode = atoi(argv[1]);
    unsigned long long seed = strtoull(argv[2], 0, 10);
    int n = atoi(argv[3]);
    int m = atoi(argv[4]);
    int wmax = atoi(argv[5]);
    int Lfix = argc > 6 ? atoi(argv[6]) : 0;
    mt19937_64 rng(seed * 1000003ULL + mode * 7919ULL + 17);
    auto rnd = [&](ll l, ll r) -> ll {
        if (r < l) r = l;
        return l + (ll)(rng() % (unsigned long long)(r - l + 1));
    };
    auto W = [&](ll l, ll r) -> int {
        l = max<ll>(1, min<ll>(l, wmax));
        r = max<ll>(l, min<ll>(r, wmax));
        return (int)rnd(l, r);
    };
    vector<array<int, 3>> e;
    auto add = [&](int u, int v, int w) {
        if (u != v) e.push_back({u, v, w});
    };
    int L = (int)rnd(1, n);

    if (mode == 0) {
        while ((int)e.size() < m) add(rnd(1, n), rnd(1, n), W(1, wmax));
    } else if (mode == 1) {
        for (int i = 1; i < n; i++) add(i, i + 1, W(1, wmax / 10));
        while ((int)e.size() < m) add(rnd(1, n), rnd(1, n), W(wmax / 2, wmax));
    } else if (mode == 2) {
        int k = (int)rnd(1, n - 1);
        for (int t = 0; t < m; t++) {
            int u = (int)rnd(1, n), v = (int)rnd(1, n);
            if ((u <= k) == (v <= k)) add(u, v, W(1, wmax));
        }
    } else if (mode == 3) {
        for (int i = 2; i <= n; i++) add(i, (int)rnd(1, i - 1), wmax);
        while ((int)e.size() < m) add(rnd(1, n), rnd(1, n), wmax);
    } else if (mode == 4) {
        int r = (int)rnd(2, 4);
        vector<int> inner;
        for (int i = 2; i < n; i++) inner.push_back(i);
        shuffle(inner.begin(), inner.end(), rng);
        vector<int> sz(r, 0);
        for (size_t i = 0; i < inner.size(); i++) sz[rnd(0, r - 1)]++;
        sort(sz.begin(), sz.end());
        size_t idx = 0;
        for (int j = 0; j < r; j++) {
            int B = max(1, wmax - j * (wmax / (r + 1)));
            vector<int> nodes = {1};
            for (int t = 0; t < sz[j]; t++) nodes.push_back(inner[idx++]);
            nodes.push_back(n);
            int special = (int)rnd(0, (ll)nodes.size() - 2);
            for (size_t t = 0; t + 1 < nodes.size(); t++)
                add(nodes[t], nodes[t + 1], (int)t == special ? B : W(B / 2, B));
        }
        while ((int)e.size() < m) {
            int u = (int)rnd(1, n), v = (int)rnd(1, n);
            add(u, v, W(wmax / 2, wmax));
        }
    } else if (mode == 5) {
        int c = n >= 3 ? (int)rnd(2, n - 1) : 1;
        for (int i = 1; i <= n; i++) add(c, i, W(1, wmax));
        while ((int)e.size() < m) add(rnd(1, n), rnd(1, n), W(1, wmax));
        L = (int)rnd(1, min(n, 3));
    } else {
        while ((int)e.size() < m) add(rnd(1, n), rnd(1, n), W(1, wmax));
        L = 1;
    }
    if (Lfix > 0) L = Lfix;

    shuffle(e.begin(), e.end(), rng);
    printf("%d %d %d\n", n, (int)e.size(), L);
    for (auto &x : e) {
        if (rng() & 1) swap(x[0], x[1]);
        printf("%d %d %d\n", x[0], x[1], x[2]);
    }
    return 0;
}
