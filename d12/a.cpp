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

typedef struct Req {
  ll w, h;
  vector<ll> c;
} Req;

vector<vector<vector<bool>>> in;
vector<Req> req;

void parse_input() {
  string line;
  while (getline(cin, line)) {
    if (line.empty()) continue;
    size_t cpos = line.find(':');
    if (cpos == string::npos) continue;
    string header = line.substr(0, cpos);
    if (header.find('x') == string::npos) {
      vector<vector<bool>> mat;
      for (ll i = 0; i < 3; i++) {
        string rs; vector<bool> r;
        if (!getline(cin, rs)) break;
        if (rs.empty()) { i--; continue; }
        for (char ch : rs) r.push_back(ch == '#');
        mat.push_back(r);
      }
      in.push_back(mat);
    } else {
      Req r; char x; ll val;
      stringstream ssHead(header);
      ssHead >> r.w >> x >> r.h;
      stringstream ssVals(line.substr(cpos + 1));
      while (ssVals >> val) r.c.push_back(val);
      req.push_back(r);
    }
  }
}

// this just checks if the total area is bigger than the
// sum of all shapes' areas, since we dont have overlapping
vector<Req> purge_impossible() {
  vector<ll> szs(in.size(), 0); ll i = 0;
  for (vector<vector<bool>> ma : in) {
    for (auto l : ma) {
      for (auto b : l) {
        if (b) szs[i]++;
      }
    }
    i++;
  }

  vector<Req> ok;
  for (auto r : req) {
    ll a = r.w * r.h, t = 0;
    for (ull i = 0; i < r.c.size(); i++)
      t += r.c[i] * szs[i];
    if (t <= a) ok.push_back(r);
  }
  return ok;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  parse_input();
  req = purge_impossible();

  // XD
  cout << req.size() << nl;
}
