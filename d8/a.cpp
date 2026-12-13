#include <bits/stdc++.h>
using namespace std;
#ifdef LOCAL
#include "debug.h"
#else
#define debug(...) 42
#define debug_matrix(...) 42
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

#define MAX 1000LL

struct pt { ll x, y, z; };

using edge = pair<double, ii>;

vector<edge> ds;
vector<pt> ps;
ll n;

struct DSU {
  vector<int> p, sz;
  DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
  int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
  bool unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return false;
    if (sz[a] < sz[b]) swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
    return true;
  }
  int size(int x) { return sz[find(x)]; }
};

double dist3D(pt& a, pt& b) { return hypot(a.x - b.x, a.y - b.y, a.z - b.z); }

void solve1() {
  DSU dsu(n);
  ll circ = n;

  for (ll i = 0; i < min(MAX, n); i++)
    circ -= dsu.unite(ds[i].yy.xx, ds[i].yy.yy);

  vector<int> szs;
  for (ll i = 0; i < n; i++)
    if (dsu.find(i) == i)
      szs.push_back(dsu.sz[i]);

  sort(szs.rbegin(), szs.rend());

  ll tot = 1;
  for (int i = 0; i < 3; i++) tot *= szs[i];

  cout << "Circuits:  " << circ << nl;
  cout << "Top3 mult: " << tot << nl;
}

void solve2() {
  DSU dsu(n);

  for (auto [d, p] : ds) {
    if (dsu.unite(p.xx, p.yy)) {
      if (dsu.size(p.xx) == n) {
        cout << "Last 2 xs: " << ps[p.xx].x * ps[p.yy].x << nl;
        break;
      }
    }
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  char comma;
  ll x, y, z;

  while (cin >> x >> comma >> y >> comma >> z)
    ps.push_back({x, y, z});

  n = ps.size();

  for (ll i = 0; i < n; i++)
    for (ll j = 0; j < i; j++)
      ds.push_back({dist3D(ps[i], ps[j]), {i, j}});

  sort(ds.begin(), ds.end());

  solve1();
  solve2();
}
