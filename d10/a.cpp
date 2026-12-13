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

#include "Fraction.h"

using mi = vector<vector<ll>>;
using mf = vector<vector<Fraction>>;

typedef struct Line {
  ll mask;
  vector<ll> masks;
  vector<vector<ll>> tuples;
  vector<ll> target;
} Line;

Line parseLine(string& line) {
  Line l;
  l.mask = 0;

  stringstream ss(line);
  char ch;

  // [.##.]
  ss >> ch;
  string tstr;
  while (ss >> ch && ch != ']') tstr += ch;
  for (ull i = 0; i < tstr.size(); i++)
    if (tstr[i] == '#') l.mask |= (1ULL << i);

  while (ss >> ch) {
    // (...) (...)
    if (ch == '(') {
      vector<ll> curr;
      ll num, mask = 0;
      while (ss >> num) {
        mask |= (1ULL << num);
        curr.push_back(num);
        ss >> ch;
        if (ch == ')') break;
      }

      l.tuples.push_back(curr);
      l.masks.push_back(mask);
    }
    // {...}
    else if (ch == '{') {
      ll num;
      while (ss >> num) {
        l.target.push_back(num);
        ss >> ch;
        if (ch == '}') break;
      }
      break;
    }
  }

  return l;
}

ll bfs(Line& l) {
  queue<ii> q;
  unordered_set<ll> vis;

  q.push({0, 0});
  vis.insert(0);

  while (!q.empty()) {
    auto [curr, d] = q.front();
    q.pop();

    for (auto m : l.masks) {
      ll nxt = curr ^ m;

      if (nxt == l.mask)
        return d+1;

      if (vis.find(nxt) == vis.end()) {
        vis.insert(nxt);
        q.push({nxt, d+1});
      }
    }
  }

  return -1;
}

void gen_comb(vector<ll>& free, ll mexp, ll i, vector<ll>& curr, mi& res) {
    if (i == ll(free.size())) { res.push_back(curr); return; }

    for (ll val = 0; val <= mexp; val++) {
        curr.push_back(val);
        gen_comb(free, mexp, i + 1, curr, res);
        curr.pop_back();
    }
}

mf build_ma(Line& l) {
    ll m = l.target.size(), n = l.tuples.size();
    mf ma (m, vector<Fraction>(n+1, Fraction(0,1)));

    for (ll i = 0; i < m; i++)
        ma[i][n] = Fraction(l.target[i], 1);

    for (ll j = 0; j < n; j++)
        for (auto i : l.tuples[j])
            if (i < m)
                ma[i][j] = Fraction(1, 1);

    return ma;
}

mf gauss(mf& ma, ll n, vector<ll>& free) {
    ll rs = ma.size();
    ll cs = ma[0].size();
    ll ri = 0;

    free.clear();

    for (ll c = 0; c < n; c++) {
        // get pivot
        ll pr = -1;
        for (ll r = ri; r < rs; r++) {
            if (ma[r][c] != 0) {
                pr = r; break;
            }
        }

        if (pr == -1) {
            free.push_back(c);
            continue;
        }

        // swap
        swap(ma[ri], ma[pr]);

        // make pivot 1
        Fraction p = ma[ri][c];
        for (ll i = c; i < cs; i++)
            ma[ri][i] = ma[ri][i] / p;

        // elim other
        for (ll i = 0; i < rs; i++) {
            if (i == ri) continue;
            Fraction f = ma[i][c];
            if (f == 0) continue;

            for (ll j = c; j < cs; j++)
                ma[i][j] = ma[i][j] - f * ma[ri][j];
        }
        ri++;
    }

    return ma;
}

bool all_zero(vector<Fraction>& l) {
    for (auto f : l)
      if (f != 0) return false;
    return true;
}

ll min_presses(Line& l) {
    ll m = l.target.size();
    ll n = l.tuples.size();
    auto ma = build_ma(l);
    vector<ll> free;
    ma = gauss(ma, n, free);

    ll best = oo;

    if (free.empty()) {
        ll s = 0;
        for (ll i = 0; i < n; i++) {
            for (ll r = 0; r < m; r++) {
                if (ma[r][i] == 1) {
                    ll val = ma[r][n].toInt();
                    if (val < 0) {
                        s = oo;
                        break;
                    }
                    s += val;
                    break;
                }
            }
        }
        best = min(best, s);
    } else {
        mi comb;
        vector<ll> curr;
        ll mexp = *max_element(l.target.begin(), l.target.end());
        gen_comb(free, mexp, 0LL, curr, comb);

        for (auto co : comb) {
            bool ok = true;
            ll tot = 0;

            for (auto v : co) {
                tot += v;
                if (tot > best) { ok = false; break; }
            }
            if (!ok) continue;

            vector<bool> pu (n, false);
            vector<ll> pva (n, 0);

            for (ll r = 0; r < m; r++) {
                bool zeroed = all_zero(ma[r]);
                if (zeroed && ma[r][n] == 0) continue;
                if (zeroed && ma[r][n] != 0) { ok = false; break; }

                ll pc = -1;
                for (ll c = 0; c < n; c++) {
                    if (ma[r][c] != 0) {
                        pc = c; break;
                    }
                }
                if (pc == -1) continue;

                Fraction sum_free = Fraction(0,1);
                for (ull k = 0; k < free.size(); k++)
                    sum_free = sum_free + ma[r][free[k]] * Fraction(co[k], 1);

                Fraction pv = (ma[r][n] - sum_free) / ma[r][pc];

                if (!pv.isInt() || pv.toInt() < 0) {
                    ok = false; break;
                }

                ll val = pv.toInt();
                if (pu[pc] && pva[pc] != val) { ok = false; break; }

                pu[pc] = true;
                pva[pc] = val;
                tot += val;

                if (tot > best) { ok = false; break; }
            }

            if (ok) best = min(best, tot);
        }
    }

    return best;
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  string line;
  vector<Line> in;

  while (getline(cin, line))
    in.push_back(parseLine(line));

  ll ans1 = 0, ans2 = 0;
  for (auto l : in)
    ans1 += bfs(l);

  for (auto l : in) {
      ll a = min_presses(l);
      if (a == oo) cerr << "FUCK" << nl;
      ans2 += a;
  }

  cout << ans1 << nl;
  cout << ans2 << nl;
}
