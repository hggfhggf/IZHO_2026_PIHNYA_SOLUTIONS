#include<bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx,avx2,bmi,bmi2,sse,sse2,sse3,sse4,popcnt,lzcnt")
#define all(a) a.begin(),a.end()
// #define int long long
using namespace std;
vector<pair<int, int> >g[100001];
int tim = 0;
int tin[100005];
int ord[100005];
vector<int>ind[100005];
vector<int>pref[100005];
int n;
int sz[100005];
const int A = 500;
const int B = 201;
int cnt[A][200001];
int p[100001];
int mn[A];
int mx[A];
int dp[A];
void dfs(int v) {
    tin[v] = ++tim;
    sz[v] = 1;
    pref[v].push_back(0);
    for (auto [u, w] : g[v]) {
        if (!tin[u]) {
            dfs(u);
            sz[v] += sz[u];
            pref[v].push_back(sz[u]);
        } else {
            pref[v].push_back(-67);
        }
    }
    for (auto &u : pref[v]) {
        if (u == -67) {
            u = n - sz[v];
        }
    }
    for (int j = 1; j < pref[v].size(); j++) {
        pref[v][j] += pref[v][j - 1];
    }
}
int get(int v, int i) {
    for (auto u : ind[i]) {
        if (u < g[v].size() and g[v][u].second == i) {
            return u;
        }
    }
}
void move_to(int i, int v, int u) {
    int indv = get(v, i);
    int indu = get(u, i);
    int a = pref[v][indv] + 1;
    int b = pref[u][indu] + 1;
    int c = pref[u][pref[u].size() - 1] - pref[u][indu + 1];
    int d = pref[v][pref[v].size() - 1] - pref[v][indv + 1];
    for (int j = 0; j < A; j++) {
        int l = max(j * B, 1);
        int r = min(j * B + B - 1, n);
        if (l > r) {
            break;
        }
        if (mx[j] <= a) {
            dp[j] += b;
            mx[j] += b;
            mn[j] += b;
        } else if (mn[j] > a and mx[j] <= a + b) {
            dp[j] -= a;
            mx[j] -= a;
            mn[j] -= a;
        } else if (mn[j] > a + b and mx[j] <= a + b + c) {
            dp[j] += d;
            mx[j] += d;
            mn[j] += d;
        } else if (mn[j] > a + b + c) {
            dp[j] -= c;
            mx[j] -= c;
            mn[j] -= c;
        } else {
            int t = j;
            mx[t] = -INT_MAX;
            mn[t] = INT_MAX;
            for (int j = l; j <= r; j++) {
                cnt[t][tin[j] - p[j] + 100000] -= 1;
                tin[j] += dp[t];
                if (tin[j] <= a) {
                    tin[j] += b;
                } else if (tin[j] <= a + b) {
                    tin[j] -= a;
                } else if (tin[j] <= a + b + c) {
                    tin[j] += d;
                } else {
                    tin[j] -= c;
                }
                cnt[t][tin[j] - p[j] + 100000] += 1;
                mx[t] = max(mx[t], tin[j]);
                mn[t] = min(mn[t], tin[j]);
            }
            dp[t] = 0;
        }
    }
}
int ans[100005];
bool was[100005];
bool cmp(int a, int b) {
    return tin[a] < tin[b];
}
void build() {
    fill(mn, mn + A, INT_MAX);
    fill(mx, mx + A, -INT_MAX);
    for (int j = 1; j <= n; j++) {
        dp[j / B] = 0;
    }
    int ttin[n + 1] = {};
    for (int i = 1; i <= n; i++) {
        ttin[p[i]] = tin[i];
    }
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1; i <= n; i++) {
        tin[i] = ttin[p[i]];
    }
    for (int j = 1; j <= n; j++) {
        cnt[j / B][tin[j] - p[j] + 100000] += 1;
        mx[j / B] = max(mx[j / B], tin[j]);
        mn[j / B] = min(mn[j / B], tin[j]);
    }
}
int itd = 0;
void dfs_perepodka(int v) {
    was[v] = 1;
    for (int j = 0; j < A; j++) {
        int l = max(j * B, 1);
        int r = min(j * B + B - 1, n);
        if (l > r) {
            break;
        }
        ans[v] += cnt[j][-dp[j]+100000];
    }
    auto o = g[v];
    random_shuffle(all(o));
    for (auto [u, w] : o) {
        if (!was[u]) {
            move_to(w, v, u);
            dfs_perepodka(u);
            move_to(w, u, v);
        }
    }
}
main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    fill(mn, mn + A, INT_MAX);
    fill(mx, mx + A, -INT_MAX);
    cin >> n;
    iota(p + 1, p + n + 1, 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ind[i].push_back(g[u].size());
        ind[i].push_back(g[v].size());
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    dfs(1);
    build();
    dfs_perepodka(1);
    for (int i = 1; i <= n; i++) {
        cout << ans[i] << ' ';
    }
    cout << endl;
}