// 00:26:46

/*
닭이 같은 위치에 여러 마리가 있을 수도 있는데 그걸 고려하지 못하고 multiset이
아닌 set을 사용함 이거 빼고는 16분 정도 걸린듯
 */
#include <bits/stdc++.h>
#define endl '\n'

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int c, n;
vector<pii> cows;
multiset<int> chic;

void solve() {
  sort(cows.begin(), cows.end(),
       [](pii a, pii b) { return a.second < b.second; });
  int cnt = 0;
  for (auto [s, e] : cows) {
    auto iter = chic.lower_bound(s);
    if (iter == chic.end()) {
      continue;
    } else if (*iter > e) {
      continue;
    }
    cnt++;
    chic.erase(iter);
  }
  cout << cnt;
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  cin >> c >> n;
  cows.resize(n);
  for (int i = 0; i < c; i++) {
    int a;
    cin >> a;
    chic.insert(a);
  }
  for (auto& [a, b] : cows) {
    cin >> a >> b;
  }
  solve();
  return 0;
}