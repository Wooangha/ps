#include <bits/stdc++.h>
#define endl '\n'

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int R, C, H, W;
int board[3030][3030];
int psum[3030][3030];

bool check(int mid) {
  for (int i = 1; i <= R; i++) {
    for (int j = 1; j <= C; j++) {
      int val = (board[i][j] <= mid) ? 1 : 0;
      psum[i][j] = psum[i - 1][j] + psum[i][j - 1] - psum[i - 1][j - 1] + val;
    }
  }

  int threshold = (H * W) / 2 + 1;

  for (int i = H; i <= R; i++) {
    for (int j = W; j <= C; j++) {
      int cnt =
          psum[i][j] - psum[i - H][j] - psum[i][j - W] + psum[i - H][j - W];
      if (cnt >= threshold) return true;
    }
  }
  return false;
}

void solve() {
  int lo = 1, hi = R * C;
  int ans = hi;

  while (lo <= hi) {
    int mid = (lo + hi) / 2;
    if (check(mid)) {
      ans = mid;
      hi = mid - 1;
    } else {
      lo = mid + 1;
    }
  }

  cout << ans << endl;
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  cin >> R >> C >> H >> W;

  for (int i = 1; i <= R; i++) {
    for (int j = 1; j <= C; j++) {
      cin >> board[i][j];
    }
  }

  solve();
  return 0;
}