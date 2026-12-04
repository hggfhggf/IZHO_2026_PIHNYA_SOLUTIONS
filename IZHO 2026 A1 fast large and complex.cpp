#include<bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx,avx2,bmi,bmi2,sse,sse2,sse3,sse4,popcnt,lzcnt")
#define all(a) a.begin(),a.end()
// #define int long long
using namespace std;
main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n, q;
    cin >> n >> q;
    string s[n + 1];
    int x[n + 1];
    int mx = 0;
    vector<int>as,os;
    for (int i = 1; i <= n; i++) {
        cin >> s[i] >> x[i];
        for (int j = 0; j < 20; j++) {
            if ((x[i] >> j) & 1) {
                mx = max(mx, j);
            }
        }
        if (s[i] == "and") {
            as.push_back(x[i]);
        } else {
            os.push_back(x[i]);
        }
    }
    sort(all(as));
    sort(all(os));
    // reverse(all(as));
    // reverse(all(os));
    as.erase(unique(all(as)), as.end());
    os.erase(unique(all(os)), os.end());
    random_shuffle(all(os));
    random_shuffle(all(as));
    if (min(os.size(), as.size()) >= 1) {
        while (q--) {
            int a, b;
            cin >> a >> b;
            for (int j = 0; j < 20; j++) {
                if ((a >> j) & 1) {
                    mx = max(mx, j);
                }
                if ((b >> j) & 1) {
                    mx = max(mx, j);
                }
            }
            vector<int>ans;
            vector<string>anse;
            int cur1 = b, cur2 = b;
            int pr = ((1 << mx) * 2 - 1);
            for (int k = 0; k <= mx; k++) {
                int t = ans.size();
                for (auto u : as) {
                    if ((cur1 & u) != cur1) {
                        continue;
                    }
                    int o = ((pr - u) & (pr - cur2));
                    if (o) {
                        ans.push_back(u);
                        anse.push_back("and");
                        cur2 |= o;
                        bool e = 1;
                        for (int j = 0; j <= mx; j++) {
                            int c1b = (cur1 >> j) & 1;
                            int c2b = (cur2 >> j) & 1;
                            int ab = (a >> j) & 1;
                            if (ab == c1b or ab == c2b) {
                            } else {
                                e = 0;
                            }
                        }
                        if (e) {
                            break;
                        }
                        // break;
                    }
                }
                for (auto u : os) {
                    if ((cur2 | u) != cur2) {
                        continue;
                    }
                    int o = ((u) & (cur1));
                    if (o) {
                        ans.push_back(u);
                        anse.push_back("or");
                        cur1 -= o;
                        bool e = 1;
                        for (int j = 0; j <= mx; j++) {
                            int c1b = (cur1 >> j) & 1;
                            int c2b = (cur2 >> j) & 1;
                            int ab = (a >> j) & 1;
                            if (ab == c1b or ab == c2b) {
                            } else {
                                e = 0;
                            }
                        }
                        if (e) {
                            break;
                        }
                        // break;
                    }
                }
                bool e = 1;
                for (int j = 0; j <= mx; j++) {
                    int c1b = (cur1 >> j) & 1;
                    int c2b = (cur2 >> j) & 1;
                    int ab = (a >> j) & 1;
                    if (ab == c1b or ab == c2b) {
                    } else {
                        e = 0;
                    }
                }
                if (e) {
                    break;
                }
                if (!e and ans.size() == t) {
                    break;
                }
            }
            bool e = 1;
            for (int j = 0; j <= mx; j++) {
                int c1b = (cur1 >> j) & 1;
                int c2b = (cur2 >> j) & 1;
                int ab = (a >> j) & 1;
                if (ab == c1b or ab == c2b) {
                } else {
                    e = 0;
                }
            }
            if (e) {
                reverse(ans.begin(), ans.end());
                reverse(anse.begin(), anse.end());
                cout << ans.size() << endl;
                for (int i = 0; i < ans.size(); i++) {
                    cout<< anse[i] << ' ' << ans[i] << endl;
                }
            } else {
                cout << -1 << endl;
            }
        }
    } else {
        while (q--) {
            int a, b;
            cin >> a >> b;
            for (int j = 0; j < 20; j++) {
                if ((a >> j) & 1) {
                    mx = max(mx, j);
                }
                if ((b >> j) & 1) {
                    mx = max(mx, j);
                }
            }
            vector<int>ans;
            vector<string>anse;
            int cur1 = b, cur2 = b;
            int pr = ((1 << mx) * 2 - 1);
            for (int k = 0; k <= mx; k++) {
                int t = ans.size();
                for (auto u : as) {
                    if ((cur1 & u) != cur1) {
                        continue;
                    }
                    int o = ((pr - u) & (pr - cur2));
                    if (o) {
                        ans.push_back(u);
                        anse.push_back("and");
                        cur2 |= o;
                        bool e = 1;
                        for (int j = 0; j <= mx; j++) {
                            int c1b = (cur1 >> j) & 1;
                            int c2b = (cur2 >> j) & 1;
                            int ab = (a >> j) & 1;
                            if (ab == c1b or ab == c2b) {
                            } else {
                                e = 0;
                            }
                        }
                        if (e) {
                            break;
                        }
                        break;
                    }
                }
                for (auto u : os) {
                    if ((cur2 | u) != cur2) {
                        continue;
                    }
                    int o = ((u) & (cur1));
                    if (o) {
                        ans.push_back(u);
                        anse.push_back("or");
                        cur1 -= o;
                        bool e = 1;
                        for (int j = 0; j <= mx; j++) {
                            int c1b = (cur1 >> j) & 1;
                            int c2b = (cur2 >> j) & 1;
                            int ab = (a >> j) & 1;
                            if (ab == c1b or ab == c2b) {
                            } else {
                                e = 0;
                            }
                        }
                        if (e) {
                            break;
                        }
                        break;
                    }
                }
                bool e = 1;
                for (int j = 0; j <= mx; j++) {
                    int c1b = (cur1 >> j) & 1;
                    int c2b = (cur2 >> j) & 1;
                    int ab = (a >> j) & 1;
                    if (ab == c1b or ab == c2b) {
                    } else {
                        e = 0;
                    }
                }
                if (e) {
                    break;
                }
                if (!e and ans.size() == t) {
                    break;
                }
            }
            bool e = 1;
            for (int j = 0; j <= mx; j++) {
                int c1b = (cur1 >> j) & 1;
                int c2b = (cur2 >> j) & 1;
                int ab = (a >> j) & 1;
                if (ab == c1b or ab == c2b) {
                } else {
                    e = 0;
                }
            }
            if (e) {
                reverse(ans.begin(), ans.end());
                reverse(anse.begin(), anse.end());
                cout << ans.size() << endl;
                for (int i = 0; i < ans.size(); i++) {
                    cout<< anse[i] << ' ' << ans[i] << endl;
                }
            } else {
                cout << -1 << endl;
            }
        }
    }
}