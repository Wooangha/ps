/*
1:30:xx

dp 왤케 어렵지.................. 답지 봄
dp인 거 같긴 했는데 더 접근을 못함

idea: '숫자'는 중요하지 않다.
즉, 1 2 3 4 를 배치하는 것과 3 7 9 10 을 배치하는 것은 같은 경우다.
위에서 처음 3을 배치하는 것과 9를 배치하는 것은 같다.
이를 통해서 알 수 있는 것은
배치 중인 것보다 작은 수들의 개수, 큰 수들의 개수가 중요하다는 것이다.

현재 상태를
(
  몇번째로 배치하는 것인지(총 몇개 남았는지, 몇 개 소모했는지),
  현재 배치하는 것보다 작은 수의 개수,
  큰 수의 개수,
  다음에 큰 것을 배치해야하는지
) 로 나타내자

여기서 첫번째 값은 2, 3번째 값으로 역산할 수 있기에 굳이 필요 없다.
그래서 빼도 됨
같은 상태면 이제 경우의 수가 같아진다.
이제 이걸 dp로 풀자. (memo)

큰 것을 배치해야하는 경우와 작은 것을 배치해야하는 경우를 나누었기에..
큰 것을 배치해야하는 경우 모든 경우에 대해서 또 값을 구하면 된다.
작은 것도 마찬가지.

그렇게 해서 풀면된다.
*/

#include <bits/stdc++.h>
#define endl '\n'
#define forr(i, a, b) for (auto i = a; i != b; i++)
#define fore(i, a, b) for (int i = b - 1; i >= a; i--)

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int n;
ll dp[110][110][2];
const ll MOD = 1'000'000;

ll get_ans(int nth, int small_cnt, int big_cnt, bool next_bigger) {
  if (nth == n) return 1;
  auto& ret = dp[small_cnt][big_cnt][next_bigger];
  if (ret != -1) return ret;

  ret = 0;
  if (next_bigger) {
    if (big_cnt == 0) {
      return ret;
    }
    forr(i, 1, big_cnt + 1) {
      ret += get_ans(nth + 1, small_cnt + i - 1, big_cnt - i, false);
      ret %= MOD;
    }
  } else {
    if (small_cnt == 0) {
      return ret;
    }
    forr(i, 1, small_cnt + 1) {
      ret += get_ans(nth + 1, i - 1, small_cnt + big_cnt - i, true);
      ret %= MOD;
    }
  }
  return ret;
}

void solve() {
  memset(dp, -1, sizeof(dp));
  if (n == 1) {
    cout << 1;
    return;
  } else if (n == 2) {
    cout << 2;
    return;
  }
  ll ans = 0;
  forr(i, 1, n + 1) {
    ans += get_ans(1, i - 1, n - i, true);
    ans %= MOD;
    ans += get_ans(1, i - 1, n - i, false);
    ans %= MOD;
  }
  cout << ans;
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  cin >> n;
  solve();
  return 0;
}