/*
44:38

multiset을 잘 이용하는 문제
set에 넣을 때 정렬된다는 것을 이용해서 넣고 바로 양 옆의 값을 얻고
그 얻은 둘의 차를 차이들을 모아둔 set에서 지운다.
그 다음 양 옆과의 차를 다시 넣는다.
계속 반복하면서 차이들이 모두 같은지 확인. 이것도 맨 앞과 뒤를 비교해서
바로 얻을 수 있음
*/

#include <bits/stdc++.h>
#define endl '\n'

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int n;
vector<int> v;
multiset<ll> gaps, nums;

void solve() {
  for (int i = 0; i < n; i++) {
    int now = v[i];
    auto iter = nums.insert(now);
    if (i == 0) {
      cout << 1 << endl;
      continue;
    }
    if (iter == nums.begin()) {
      auto iter_next = iter;
      iter_next++;
      // cout << *iter_next << ' ' << *iter << endl;
      gaps.insert(*iter_next - *iter);
    } else if (++iter == nums.end()) {
      iter--;
      auto iter_prev = iter;
      iter_prev--;
      // cout << *iter_prev << ' ' << *iter << endl;
      gaps.insert(*iter - *iter_prev);
    } else {
      iter--;
      auto iter_prev = iter, iter_next = iter;
      iter_prev--, iter_next++;
      // cout << *iter_prev << ' ' << *iter << ' ' << *iter_next << endl;
      gaps.erase(gaps.find(*iter_next - *iter_prev));
      gaps.insert(*iter - *iter_prev);
      gaps.insert(*iter_next - *iter);
    }
    if (*gaps.begin() == *gaps.rbegin()) {
      cout << 1 << endl;
    } else {
      cout << 0 << endl;
    }
  }
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  cin >> n;
  v.resize(n);
  for (auto& i : v) cin >> i;
  solve();
  return 0;
}