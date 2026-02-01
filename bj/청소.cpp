/*
1:31:42

k개만큼 슬라이딩 윈도우로 풀어야 함.
그런데 그때마다 계속 처음부터 계산하면 시간초과
그래서 바로바로 업데이트를 할 수 있는 방법이 있어야 함.
-> 하나를 빼고 하나를 추가로 넣는 것이고, 각각을 빠르게 하면 됨
-> map을 이용하면 넣고 양 옆의 값이 무엇인지 등을 logn에 알 수 있음
그런 식으로 접근하면 문제를 풀 수 있음

처음에 int 로 풀었는데 ll로 해야 전체 정답이었음
이런 것들 좀 고려해봐야 할 듯

*/

#include <bits/stdc++.h>
#define endl '\n'
#define forr(i, a, b) for (auto i = a; i != b; i++)
#define fore(i, a, b) for (int i = b - 1; i >= a; i--)

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int n, k;
vector<int> v;
map<int, int> m;  // num -> idx

void solve() {
  if (k == 1) {
    cout << 0;
    return;
  }
  forr(i, 0, k) { m.insert({v[i], i}); }
  ll ans = __LONG_LONG_MAX__;
  ll val = 0;
  forr(iter, m.begin(), --m.end()) {
    auto next_iter = iter;
    next_iter++;

    int dist = iter->second - next_iter->second;
    val += abs(dist);
  }
  ans = min(ans, val);

  forr(i, k, n) {
    int rm = v[i - k], add = v[i];
    auto rm_iter = m.find(rm);
    int rm_idx = rm_iter->second;
    auto prev_iter = m.end(), next_iter = m.end();
    if (*rm_iter != *(m.begin())) {
      prev_iter = rm_iter;
      prev_iter--;
      val -= abs(rm_iter->second - prev_iter->second);
    }
    if (*rm_iter != *(m.rbegin())) {
      next_iter = rm_iter;
      next_iter++;
      val -= abs(rm_iter->second - next_iter->second);
    }
    if (prev_iter != m.end() && next_iter != m.end())
      val += abs(prev_iter->second - next_iter->second);
    m.erase(rm_iter);

    auto new_iter = m.insert({add, i}).first;
    prev_iter = m.end(), next_iter = m.end();
    if (*new_iter != *(m.begin())) {
      prev_iter = new_iter;
      prev_iter--;
      val += abs(prev_iter->second - new_iter->second);
    }
    if (*new_iter != *(m.rbegin())) {
      next_iter = new_iter;
      next_iter++;
      val += abs(next_iter->second - new_iter->second);
    }
    if (prev_iter != m.end() && next_iter != m.end()) {
      val -= abs(next_iter->second - prev_iter->second);
    }
    ans = min(val, ans);
  }
  cout << ans;
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  cin >> n >> k;
  v.resize(n);
  for (auto& i : v) cin >> i;
  solve();
  return 0;
}