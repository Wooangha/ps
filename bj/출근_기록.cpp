/*
59:17

dp 어렵다잉.. 답지 봄
대충 dp라는 거는 눈치를 챘는데 점화식을 어케 세워야할지 몰랐음

일단 문자열 같은 거는 시작을 보지 말고 끝을 보는 게 맞는 듯..
끝이 어떻게 끝나는가. 이 끝 뒤에 무엇을 붙일 수 있는가. 이런 걸 봐야되는 거 같음
여기서는 dp[A cnt][B cnt][C cnt][prev][prev prev] 이렇게 저장함
why? C가 전과 전전에 영향을 받기에 이것도 저장해야 함
그래서 위와 같이 dp를 쓸 수 있는데 근데 여기서 어케 점화식을 세우는가

처음에는 1개씩 있는 상태, prev prev는 1개뿐이니 아무거나 넣어도 됨
그렇게 만들고 나서 마지막에 A를 추가, B를 추가, ... 이렇게 함
중요한 것 또 하나는 처음 넣는 것과 아닌 것을 구분해야 함.
그것은 cnt가 1이면 처음, 보다 크면 처음이 아님
처음이면 딱히 제약이 없기에...

아무튼 그런 식으로 풀면 됨
*/
#include <bits/stdc++.h>
#define endl '\n'

using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int cnt[10];
string s;
int p = 0;
int tot;
string dp[51][51][51][4][4];

void solve() {
  tot = cnt[0] + cnt[1] + cnt[2];
  s.resize(tot);

  for (int i = 0; i <= 2; i++) {
    if (cnt[0] > 0) dp[1][0][0][0][i] = "A";
    if (cnt[1] > 0) dp[0][1][0][1][i] = "B";
    if (cnt[2] > 0) dp[0][0][1][2][i] = "C";
  }

  for (int i = 0; i <= cnt[0]; i++) {
    for (int j = 0; j <= cnt[1]; j++) {
      for (int k = 0; k <= cnt[2]; k++) {
        for (int p1 = 0; p1 <= 2; p1++) {
          for (int p2 = 0; p2 <= 2; p2++) {
            if (i > 0) {
              if (!dp[i - 1][j][k][p1][p2].empty()) {
                dp[i][j][k][0][p1] = dp[i - 1][j][k][p1][p2] + "A";
              }
            }
            if (j > 0) {
              if (!dp[i][j - 1][k][p1][p2].empty() && (j == 1 || p1 != 1)) {
                dp[i][j][k][1][p1] = dp[i][j - 1][k][p1][p2] + "B";
              }
            }
            if (k > 0) {
              if (!dp[i][j][k - 1][p1][p2].empty() &&
                  (k == 1 || (p1 != 2 && p2 != 2))) {
                dp[i][j][k][2][p1] = dp[i][j][k - 1][p1][p2] + "C";
              }
            }
          }
        }
      }
    }
  }

  for (int i = 0; i <= 2; i++)
    for (int j = 0; j <= 2; j++) {
      if (!dp[cnt[0]][cnt[1]][cnt[2]][i][j].empty()) {
        cout << dp[cnt[0]][cnt[1]][cnt[2]][i][j];
        return;
      }
    }
  cout << -1;
}

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);
  char a;
  while (cin >> a) {
    cnt[a - 'A']++;
  }
  solve();
  return 0;
}