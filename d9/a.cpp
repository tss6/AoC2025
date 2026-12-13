#include <algorithm>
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


using mii = multimap<ll, ii>;

enum { L, R, U, D };

void build_ranges(vector<ii>& c, mii& h, mii& v) {
  auto [px, py] = c[0];
  for (ull i = 1; i < c.size()+1; i++){
    auto [cx, cy] = c[i%c.size()];
    if (cx == px) v.insert({cx, {min(py, cy), max(py, cy)}});
    if (cy == py) h.insert({cy, {min(px, cx), max(px, cx)}});
    px = cx; py = cy;
  }
}

bool is_dented(mii& h, mii& v, ii p1, ii p2) {
  auto [x1, y1] = p1; auto [x2, y2] = p2;
  ll min_x = min(x1, x2), max_x = max(x1, x2);
  ll min_y = min(y1, y2), max_y = max(y1, y2);

  for (auto [x, range] : v)
    if (x > min_x && x < max_x)
      if (max(min_y, range.xx) < min(max_y, range.yy))
        return true;

  for (auto [y, range] : h)
    if (y > min_y && y < max_y)
      if (max(min_x, range.xx) < min(max_x, range.yy))
        return true;

  return false;
}

ll closest_wall(ii& p, ll mx, ll my) {
  auto [x, y] = p;

  ll dl = x, dr = mx - x;
  ll dd = y, du = my - y;

  ll min_d = dl;
  ll wall = L;
  if (dr < min_d) { min_d = dr; wall = R; }
  if (dd < min_d) { min_d = dd; wall = D; }
  if (du < min_d) wall = U;

  return wall;
}

#define ub upper_bound
#define lb lower_bound

bool is_inside(mii& h, mii& v, ll mx, ll my, ii& p) {
  bool in = false;
  auto [x, y] = p;

  auto inb = [&](auto it, ll y) { return y >= it->yy.xx && y <= it->yy.yy; };
  auto tog = [&](auto it, ll y) { if (inb(it, y)) in ^= 1; };

  switch (closest_wall(p, mx, my)) {
    case L: for (auto it = v.ub(x); it != v.begin();) tog(--it, y); break;
    case R: for (auto it = v.lb(x); it != v.end();)   tog(it++, y); break;
    case D: for (auto it = h.lb(y); it != h.end();)   tog(it++, y); break;
    case U: for (auto it = h.ub(y); it != h.begin();) tog(--it, y); break;
  }

  return in;
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  char comma; ll x, y, mx=-oo, my=-oo;
  vector<ii> c;

  while (cin >> x >> comma >> y) {
    c.push_back({x,y});
    mx = max(mx, x);
    my = max(my, y);
  }

  mii h, v;
  build_ranges(c, h, v);
  ll ans1 = -oo, ans2 = -oo;
  map<ii, ll> memo;

  for (ull i = 0; i < c.size(); i++) {
    for (ull j = i+1; j < c.size(); j++) {
      ll a = (llabs(c[i].xx - c[j].xx)+1) *
        (llabs(c[i].yy - c[j].yy)+1);

      if (a  > ans1) ans1 = a;
      if (a <= ans2) continue;

      vector<ii> tolook = {
        {c[i].xx, c[j].yy},
        {c[j].xx, c[i].yy}
      };

      for (auto p : tolook) {
        if (!memo.count(p))
          if (!(memo[p] = is_inside(h, v, mx, my, p)))
            goto cont;
      }

      if (!is_dented(h, v, c[i], c[j]))
        ans2 = a;
cont:;
    }
  }

  cout << ans1 << nl;
  cout << ans2 << nl;
}
