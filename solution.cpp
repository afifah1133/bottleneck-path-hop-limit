#include <bits/stdc++.h>
using namespace std;

int n, m, L;
vector<int> eu, ev, ew;
vector<int> startIdx, adjTo, adjW;
vector<int> distArr, que;

// Can we reach n from 1 using at most L edges, each of weight <= limit?
bool check(int limit) {
    fill(distArr.begin(), distArr.end(), -1);
    int head = 0, tail = 0;
    que[tail++] = 1;
    distArr[1] = 0;
    while (head < tail) {
        int u = que[head++];
        if (u == n) return true;
        if (distArr[u] == L) continue;
        for (int i = startIdx[u]; i < startIdx[u + 1]; i++) {
            if (adjW[i] > limit) continue;
            int v = adjTo[i];
            if (distArr[v] != -1) continue;
            distArr[v] = distArr[u] + 1;
            que[tail++] = v;
        }
    }
    return false;
}

int main() {
    if (scanf("%d %d %d", &n, &m, &L) != 3) return 1;
    eu.resize(m); ev.resize(m); ew.resize(m);
    startIdx.assign(n + 2, 0);
    for (int i = 0; i < m; i++) {
        if (scanf("%d %d %d", &eu[i], &ev[i], &ew[i]) < 0) return 1;
        startIdx[eu[i] + 1]++;
        startIdx[ev[i] + 1]++;
    }
    for (int i = 1; i <= n + 1; i++) startIdx[i] += startIdx[i - 1];
    adjTo.resize(2 * m); adjW.resize(2 * m);
    vector<int> pos(startIdx.begin(), startIdx.end());
    for (int i = 0; i < m; i++) {
        adjTo[pos[eu[i]]] = ev[i]; adjW[pos[eu[i]]++] = ew[i];
        adjTo[pos[ev[i]]] = eu[i]; adjW[pos[ev[i]]++] = ew[i];
    }
    distArr.assign(n + 1, -1);
    que.assign(n + 1, 0);

    vector<int> ws(ew);
    sort(ws.begin(), ws.end());
    ws.erase(unique(ws.begin(), ws.end()), ws.end());

    if (ws.empty() || !check(ws.back())) {
        puts("-1");
        return 0;
    }
    int lo = 0, hi = (int)ws.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (check(ws[mid])) hi = mid; else lo = mid + 1;
    }
    printf("%d\n", ws[lo]);
    return 0;
}
