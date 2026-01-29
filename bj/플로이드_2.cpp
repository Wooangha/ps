// 47:45

/* 아니 입력에 3->4 를 2번 이상 주는 게 말이 안되네;; 너무한 문제인듯 이것땜에
 * 맞왜틀했네 */

#include <bits/stdc++.h>
#define endl '\n'

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int n, m;
int w[110][110];

int dp[110][110];
const int INF = INT_MAX / 2;

vector<int> path[110][110];

void solve() {
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      dp[i][j] = w[i][j];
      if (dp[i][j] != INF) {
        path[i][j].push_back(i);
        path[i][j].push_back(j);
      } else if (i == j) {
        dp[i][j] = 0;
      }
    }
  }

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      for (int k = 1; k <= n; k++) {
        if (dp[j][i] == INF || dp[i][k] == INF) continue;
        int update = dp[j][i] + dp[i][k];
        if (update < dp[j][k]) {
          dp[j][k] = update;
          vector<int> new_path;
          new_path.insert(new_path.end(), path[j][i].begin(), path[j][i].end());
          new_path.insert(new_path.end(), path[i][k].begin() + 1,
                          path[i][k].end());
          path[j][k] = new_path;
        }
      }
    }
  }

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      cout << (dp[i][j] == INF ? 0 : dp[i][j]) << ' ';
    }
    cout << endl;
  }

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      cout << path[i][j].size() << ' ';
      for (auto i : path[i][j]) cout << i << ' ';
      cout << endl;
    }
  }
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  cin >> n >> m;
  for (int i = 1; i <= n; i++)
    for (int j = 1; j <= n; j++) w[i][j] = INF;
  for (int i = 0; i < m; i++) {
    int a, b, c;
    cin >> a >> b >> c;
    w[a][b] = min(w[a][b], c);
  }
  solve();
  return 0;
}