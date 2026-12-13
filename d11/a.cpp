#include <bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#include "debug.h"
#else
#define debug(...) 42
#endif
#define nl '\n'
#define xx first
#define yy second
#define intg long long
using ll = intg;
using ii = pair<ll, ll>;
using ull = unsigned intg;
constexpr ll M  = 1e9+7;
constexpr ll oo = numeric_limits<ll>::max();

/*                         _.,,,.._
 *                      ,d$$$$$$$SIIi:.
 *                    ,S$$$$$$$$$$SSIiIi:.
 *                   jI$$$$$$$$$$$SSIISSi:.
 *                  ,S$$$$$$$$$$$$SSIIS$Ii:
 *                 jª?$$$$$$$$$$$SSIISS$$Ii
 *                 :  ?$$$$$$$$$SS7IISS$$I:
 *                j_ /$$7`°4$$$S7:iIS$$$$I'
 *                º?"?$$:   `$k :iIIS$$S7'
 *  it works       :  ?$L,  ,d$ ` `¯j$$7'
 *   on my        ,d._J$$$$S$$$L,-*'$$
 *   machine      ?$$$$$$k:?$$ª°,  °'
 *          `°--  \:`°ºª°^`:jIS7
 *                j$k,i;/_,oSSI'
 *                ?SSS$$$$$?ª`
 *                 `ººªº"`
 */

vector<vector<ll>> g;
vector<bool> vis;
vector<ll> pos;
stack<ll> st;

ll explore(ll s, ll e) {
  if (s == e) return 1;

  ll tot = 0;
  for (ll u : g[s]) {
    if (!vis[u]) {
      vis[u] = true;
      tot += explore(u, e);
      vis[u] = false;
    }
  }

  return tot;
}

void dfs_topo(int u) {
    if (vis[u]) return;
    vis[u] = true;
    for (ll v : g[u])
      dfs_topo(v);
    st.push(u);
}

vector<ll> toposort(ll n) {
    for (ll i = 0; i < n; i++)
        dfs_topo(i);

    vector<ll> topo;
    while (!st.empty()) {
        topo.push_back(st.top());
        st.pop();
    }
    return topo;
}

ll count_paths(vector<ll>& t, ll s, ll e) {
    vector<ll> dp(g.size(), 0);
    dp[s] = 1;

    for (ll u : t)
        for (ll v : g[u])
            dp[v] += dp[u];

    return dp[e];
}

bool sort_pos(ll a, ll b) { return pos[a] < pos[b]; }

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    vector<ii> edges;
    unordered_map<string, ll> id;

    ll n = 0;
    while (getline(cin, line)) {
        string k, r, v;
        stringstream ss1(line), ss2;
        getline(ss1, k, ':');
        if (!id.count(k)) { id[k] = n; n++; }
        getline(ss1, r); ss2 << r;
        while (ss2 >> v) {
            if (!id.count(v)) { id[v] = n; n++; }
            edges.push_back({id[k], id[v]});
        }
    }

    g.assign(n, {});
    vis.assign(n, false);
    for (auto [u, v] : edges) g[u].push_back(v);

    // part 1
    cout << explore(id["you"], id["out"]) << nl;

    auto topo = toposort(n);

    pos.assign(n, 0);
    for (ll i = 0; i < n; i++) pos[topo[i]] = i;

    vector<ll> req = {id["svr"], id["fft"], id["dac"], id["out"]};
    sort(req.begin(), req.end(), sort_pos);

    ll ans = 1;
    for (ull i = 0; i < req.size()-1; i++)
        ans *= count_paths(topo, req[i], req[i+1]);

    cout << ans << nl;
}
