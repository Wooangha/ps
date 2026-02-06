/*
2:46:01 답 봄

segment tree(or fenwick tree)를 이용하는 문제였다.

조건을 만족하는 것의 수를 세야 한다.
조건이 x <= x' && y <= y'인 (x', y')인데
2개나 되기에 빡셈

여기서는 왼쪽으로 스위핑을 하면서 x <= x'을 항상 유지하도록하고
그 때 y <= y'인 y'의 수를 세는 쿼리로 만든다.
이제 스위핑을 하고, 쿼리를 묻는 문제가 되었는데
쿼리는 segment tree / fenwick tree를 이용하면 된다.

여기서 y의 좌표로 쿼리를 날리는데, y의 범위가 크기에 좌표 압축을 해야한다.


*/
#include <bits/stdc++.h>
#define endl '\n'
#define forr(i, a, b) for (auto i = a; i != b; i++)
#define fore(i, a, b) for (int i = b - 1; i >= a; i--)
#define all(v) v.begin(), v.end()

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

struct Fenwick {
  int n;
  vector<int> bit;
  Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}
  void reset(int n_) {
    n = n_;
    bit.assign(n + 1, 0);
  }
  void add(int i, int v) {
    for (; i <= n; i += i & -i) bit[i] += v;
  }
  int sumPrefix(int i) const {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
  }
  int sumRange(int s, int e) const { return sumPrefix(e) - sumPrefix(s - 1); }
  int sumAll() const { return sumPrefix(n); }
};

int n, m, q;

void solve() {
  cin >> n >> m >> q;
  vector<pii> blocks(n), papers(m), query(q);
  vector<int> y_comp;
  y_comp.reserve(m + n);
  for (auto& [a, b] : blocks) {
    cin >> a >> b;
    y_comp.push_back(b);
  }
  for (auto& [a, b] : papers) {
    cin >> a >> b;
    y_comp.push_back(b);
  }
  for (auto& [a, b] : query) cin >> a >> b;
  sort(all(papers), greater<pii>());
  sort(all(blocks), greater<pii>());

  sort(all(y_comp));
  y_comp.erase(unique(all(y_comp)), y_comp.end());
  auto get_y_comp = [&](int i) {
    return lower_bound(all(y_comp), i) - y_comp.begin() + 1;
  };
  int y_comp_cnt = y_comp.size();

  Fenwick fw(y_comp_cnt);
  vector<int> c(n);

  for (int i = 0, paper_idx = 0; i < n; i++) {
    auto [x, y] = blocks[i];
    while (paper_idx < m && papers[paper_idx].first >= x) {
      fw.add(get_y_comp(papers[paper_idx++].second), 1);
    }
    int y_comp = get_y_comp(y);
    c[i] = fw.sumRange(y_comp, y_comp_cnt);
  }
  vector<int> c_cnts(m + 1);
  for (auto i : c) {
    c_cnts[i]++;
  }
  vector<int> sum(m + 1);
  sum[0] = c_cnts[0];
  for (int i = 1; i <= m; i++) {
    sum[i] = sum[i - 1] + c_cnts[i];
  }
  for (int i = 0; i < q; i++) {
    auto [l, r] = query[i];
    if (l == 0)
      cout << sum[r];
    else
      cout << sum[r] - sum[l - 1];
    if (i < q - 1) cout << ' ';
  }
  cout << endl;
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  int t;
  cin >> t;
  while (t--) solve();
  return 0;
}