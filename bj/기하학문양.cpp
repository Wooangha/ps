#include <bits/stdc++.h>
#define endl '\n'
#define forr(i, a, b) for (auto i = a; i != b; i++)
#define fore(i, a, b) for (int i = b - 1; i >= a; i--)

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

const int MOD = 10'007;

ll a[50010], b[50010];
ll a_sum, b_sum = 1;
int n;
void solve() {
  cin >> n;
  cout << a[n] << ' ' << b[n] << endl;
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  a[1] = 1;
  for (int i = 2; i <= 50000; i++) {
    a[i] = (a[i - 1] * 3 + a_sum * 2 + 1) % MOD;
    a_sum = (a_sum + a[i - 1]) % MOD;
  }
  b[1] = 1;
  for (int i = 2; i <= 50000; i++) {
    b[i] = (i * a[i] + i * 2 * b_sum) % MOD;
    b_sum = (a[i] + b_sum) % MOD;
  }

  int t;
  cin >> t;
  while (t--) solve();
  return 0;
}